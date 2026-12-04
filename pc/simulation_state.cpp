#include "simulation_state.hpp"
#include "save_game.hpp"
#include "simulation_shop.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
namespace turismo {
namespace {
#include "generated/native/simulation_part_inventory.hpp"
unsigned word(std::span<const std::uint8_t> bytes,unsigned at){return bytes[at]|(unsigned(bytes[at+1])<<8);}
unsigned dword(std::span<const std::uint8_t> bytes,unsigned at){return word(bytes,at)|(word(bytes,at+2)<<16);}
unsigned part_bit(const CarDatabase& db,unsigned type,unsigned id){
    if(type<15 || type>35 || type==19 || !id || id>db.row_count(type))throw std::invalid_argument("Invalid owned part");
    unsigned bit=inventory_offsets[type-15]*8+id-1;if(bit>=1061*8)throw std::invalid_argument("Part outside inventory");return bit;
}
std::array<std::uint8_t,1064> mark_owned(const CarDatabase& database,const CarSettings& settings,std::span<const std::uint8_t> state,bool traded=false){
    std::array<std::uint8_t,1064> owned;std::copy_n(state.begin()+10092,owned.size(),owned.begin());
    for(unsigned type=15;type<=35;++type){if(type==19 || (traded && type==17))continue;
        auto id=word(settings,(type-13)*2);if(!id)continue;
        // US CARINF exceeds some historical per-type counts; preserve the
        // original fixed offsets while checking database and total bounds.
        if(id>database.row_count(type) || inventory_offsets[type-15]+(id-1)/8>=1061)throw std::invalid_argument("Car part outside inventory");
        --id;owned[inventory_offsets[type-15]+id/8]|=1u<<(id&7);
    }
    return owned;
}
}
SimulationState::SimulationState(std::span<std::uint8_t> state):state_(state){
    if(state.size()<save_game_offset+save_game_size)throw std::invalid_argument("Truncated Simulation save state");
    if(day()>0x7fffffffu || (day() && credits()>0x7fffffffu))throw std::invalid_argument("Invalid signed Simulation day/credit value");
    if(day() && (car_count()>100 || current_car()<-1 || current_car()>=int(car_count())))throw std::invalid_argument("Invalid saved garage selection/count");
}
unsigned SimulationState::read(unsigned offset,unsigned bytes)const{
    unsigned value=0;for(unsigned i=0;i<bytes;++i)value|=unsigned(state_[offset+i])<<(i*8);return value;
}
void SimulationState::write(unsigned offset,unsigned value,unsigned bytes){for(unsigned i=0;i<bytes;++i)state_[offset+i]=static_cast<std::uint8_t>(value>>(i*8));}
std::uint32_t SimulationState::credits()const{return read(68,4);}
SimulationEntryProgress SimulationState::entry_progress()const{return simulation_entry_progress(state_);}
std::uint32_t SimulationState::day()const{return read(72,4);}
unsigned SimulationState::car_count()const{return read(90,2);}
int SimulationState::current_car()const{return static_cast<std::int16_t>(read(88,2));}
void SimulationState::enter(){
    if(day()==0){
        // Original US save_state_reset. Preserve unrelated records/options.
        write(68,10000,4);write(72,1,4);write(88,0xffff,2);write(90,0,2);
        for(auto [offset,size]:{std::pair{492u,0x2580u},{10092u,0x425u},{11156u,8u},{11164u,8u},{11172u,8u}})
            std::fill_n(state_.begin()+offset,size,0);
    }else if(credits()>2000000000u && credits()<=0x7fffffffu)write(68,2000000000u,4);
}
CarSettings SimulationState::car(unsigned index)const{
    if(index>=car_count())throw std::out_of_range("Garage car index");
    CarSettings result;std::copy_n(state_.begin()+492+index*96,96,result.begin());return result;
}
std::uint32_t SimulationState::car_price(unsigned index)const{
    if(index>=car_count())throw std::out_of_range("Garage price index");return read(92+index*4,4);
}
bool SimulationState::commit_car_settings(const CarDatabase& db,unsigned index,const CarSettings& expected,const CarSettings& updated){
    if(index>=car_count() || car(index)!=expected)return false;
    if(word(updated,0)!=word(expected,0))throw std::invalid_argument("Session changed garage car identity or paint");
    // Rebuild first: malformed part references cannot partially overwrite a save.
    db.specification(updated);
    std::copy(updated.begin(),updated.end(),state_.begin()+492+index*96);return true;
}
void SimulationState::select_car(unsigned index,const CarDatabase* database){
    if(index>=car_count())throw std::out_of_range("Garage selection");
    if(database){auto settings=car(index);auto base=database->row(13,word(settings,0)&4095);
        // Original is_special_race_car / parts_sync_special_car.
        constexpr std::string_view codes[]={"tsplr","t-hvr","t-plr","nl33r","n-15r","mgtlr","m-tor","hnslr","h-err","afn7r","a-a7r","sipxr","d-pgr","d-phr","v-rbr"};
        auto end=std::find(base.begin(),base.begin()+16,0);std::string_view code(reinterpret_cast<const char*>(base.data()),end-base.begin());
        if(std::find(std::begin(codes),std::end(codes),code)!=std::end(codes)){
            auto owned=mark_owned(*database,settings,state_);std::copy(owned.begin(),owned.end(),state_.begin()+10092);
        }
    }
    write(88,index,2);
}
void SimulationState::advance_day(unsigned days){
    if(days>0x7fffffffu || day()>0x7fffffffu-days)throw std::overflow_error("Simulation game day overflow");write(72,day()+days,4);
}
RaceCreditAward SimulationState::award_race_credits(const std::array<unsigned,9>& purse,bool is_final,unsigned rank){
    if(!day() || credits()>2000000000u)throw std::logic_error("Simulation game not initialized");
    if(rank>=6)throw std::out_of_range("Championship finish rank");
    unsigned amount=is_final?purse[rank+1]:rank==0?purse[0]:0;
    if(amount>2000000000u)throw std::invalid_argument("Invalid championship purse");
    unsigned before=credits();auto total=unsigned(std::min<std::uint64_t>(std::uint64_t(before)+amount,2000000000u));
    write(68,total,4);
    // The original result menu displays the nominal purse even at the credit cap.
    return {amount,total-before,total};
}
ChampionshipAward SimulationState::award_championship_result(const std::array<unsigned,9>& purse,unsigned series,unsigned rank){
    if(!day() || credits()>2000000000u)throw std::logic_error("Simulation game not initialized");
    if(series>=22 || rank>=6)throw std::out_of_range("Championship result");
    unsigned amount=rank==0?purse[7]:0;
    if(amount>2000000000u)throw std::invalid_argument("Invalid championship prize");
    unsigned before=credits(),total=unsigned(std::min<std::uint64_t>(std::uint64_t(before)+amount,2000000000u));
    unsigned best=read(16556+series,1);if(!best || rank+1<best)best=rank+1;
    write(68,total,4);write(16556+series,best,1);
    bool ending=series==3 && rank==0 && read(16556,3)==0x010101;
    return {total-before,total,best,rank==0,ending};
}
bool SimulationState::grant_prize_car(const SystemData& system,const CarDatabase& database,std::string_view code,std::uint32_t seed){
    if(!day() || car_count()>100)throw std::logic_error("Simulation game not initialized");
    auto paints=system.car_colors.at(system.car_index(std::string(code))).at(0);
    if(!paints || paints>16)throw std::invalid_argument("Invalid prize car paints");
    unsigned color=(seed*17u+17u)%paints,index=car_count();
    if(index==100)return false;
    auto settings=database.settings(code,0);auto base=word(settings,0)&4095;auto specification=database.row(13,base);
    settings[1]|=static_cast<std::uint8_t>(color<<4);
    // Original garage_add_car_west stores the catalog price. Its base-record
    // pointer includes the 24-byte section header (field 412 is payload 388).
    auto price=dword(specification,388);
    std::copy(settings.begin(),settings.end(),state_.begin()+492+index*96);
    write(92+index*4,price,4);write(90,index+1,2);
    // Prize grants neither select the car nor synchronize owned tuning parts.
    return true;
}
CarPurchase SimulationState::buy_car(const CarDatabase& database,unsigned template_id,unsigned color,unsigned offer_price){
    if(!day() || car_count()>100)throw std::logic_error("Simulation game not initialized");
    if(color>15)throw std::invalid_argument("Invalid garage color");
    auto defaults=database.row(0,template_id);auto base=word(defaults,0)&4095;auto specification=database.row(13,base);
    auto price=offer_price?offer_price:dword(specification,388);
    auto money=std::uint64_t(credits())*100;
    if(money<price)return CarPurchase::InsufficientCredits;
    auto index=car_count();if(index==100)return CarPurchase::GarageFull;
    CarSettings settings;std::copy_n(defaults.begin(),settings.size(),settings.begin());
    settings[0]=static_cast<std::uint8_t>(base);settings[1]=static_cast<std::uint8_t>((base>>8)|(color<<4));
    auto owned=mark_owned(database,settings,state_);
    // Garage records are 96 bytes. The database's final 12 metadata bytes
    // are not part of a garage record and must not overwrite its next slot.
    std::copy(settings.begin(),settings.end(),state_.begin()+492+index*96);
    std::copy(owned.begin(),owned.end(),state_.begin()+10092);
    write(92+index*4,price,4);write(90,index+1,2);write(68,static_cast<unsigned>((money-price)/100),4);
    if(current_car()<0){write(88,index,2);return CarPurchase::SelectedFirstCar;}return CarPurchase::Purchased;
}
std::uint64_t SimulationState::trade_price_cents(const CarDatabase& db,const CarSettings& settings,std::uint32_t original_price)const{
    db.specification(settings);
    std::uint64_t total=original_price;
    for(unsigned type=15;type<=35;++type){
        if(type==19)continue;
        auto id=word(settings,(type-13)*2);
        if(id)total+=simulation_part_price(db,type,id);
    }
    return total;
}
CarTrade SimulationState::trade_car(const CarDatabase& db,const CarSettings& settings,std::uint32_t original_price){
    if(!day() || car_count()>100)throw std::logic_error("Simulation game not initialized");
    auto index=car_count();if(index==100)return CarTrade::GarageFull;
    auto cost=trade_price_cents(db,settings,original_price),money=std::uint64_t(credits())*100;
    if(money<cost)return CarTrade::InsufficientCredits;
    auto owned=mark_owned(db,settings,state_,true);
    // Original trade preserves the complete car and its base purchase value,
    // does not change driving selection, and excludes brake-controller ownership.
    std::copy(settings.begin(),settings.end(),state_.begin()+492+index*96);
    std::copy(owned.begin(),owned.end(),state_.begin()+10092);
    write(92+index*4,original_price,4);write(90,index+1,2);write(68,unsigned((money-cost)/100),4);
    return CarTrade::Purchased;
}
CarWash SimulationState::wash_current_car(){
    auto index=current_car();if(index<0)return CarWash::NoCar;
    auto dirt=492+unsigned(index)*96+90;if(!read(dirt,2))return CarWash::Clean;
    if(credits()<50)return CarWash::InsufficientCredits;
    write(68,credits()-50,4);write(dirt,0,2);return CarWash::Washed;
}
unsigned SimulationState::sale_price_cents(const CarDatabase& database,unsigned dealer)const{
    auto index=current_car();if(index<0)return 0;auto value=car_price(index);
    auto settings=car(index);auto specification=database.row(13,word(settings,0)&4095);
    constexpr char makers[]={'\0','t','n','a','s','m','h','l','c','v','d'};
    auto bonus=dealer<std::size(makers) && specification[0]==makers[dealer]?value/10:0;
    return (value>>1)+bonus;
}
bool SimulationState::sell_current_car(const CarDatabase& database,unsigned dealer){
    auto index=current_car();if(index<0 || !car_price(index))return false;
    auto total=std::min<std::uint64_t>(std::uint64_t(credits())*100+sale_price_cents(database,dealer),200000000000ull);
    auto count=car_count();
    for(unsigned i=index;i+1<count;++i){auto next=car(i+1);std::copy(next.begin(),next.end(),state_.begin()+492+i*96);write(92+i*4,car_price(i+1),4);}
    write(90,count-1,2);write(88,0xffff,2);write(68,static_cast<unsigned>(total/100),4);return true;
}
bool SimulationState::owns_part(const CarDatabase& db,unsigned type,unsigned id)const{
    auto bit=part_bit(db,type,id);return (state_[10092+bit/8]>>(bit&7))&1;
}
PartPurchase SimulationState::buy_part(const CarDatabase& db,unsigned type,unsigned id,unsigned racing_color){
    auto bit=part_bit(db,type,id);if(current_car()<0)return PartPurchase::Unavailable;
    if(racing_color>15)throw std::invalid_argument("Invalid racing paint");
    auto price=simulation_part_price(db,type,id);auto money=std::uint64_t(credits())*100;
    if(money<price)return PartPurchase::InsufficientCredits;
    auto settings=car(current_car());auto fitted=simulation_part_preview(db,settings,{type,id,price});
    bool permanent=type==15 || type==21 || type==28 || type==25 || type==30;
    if(type==15 || type==21 || type==28 || type==30){if(word(settings,(type-13)*2))return PartPurchase::Unavailable;}
    else if(type==25){
        if(word(settings,34))return PartPurchase::RacingModified;
        unsigned stage=db.row(25,id)[1],old=word(settings,24);
        int previous=old?db.row(25,old)[1]:-1;
        if(stage==2 && previous<=0)return PartPurchase::NeedWeightStage2;
        if(!old && stage==1)return PartPurchase::NeedWeightStage1;
        if(old && previous>=int(stage))return PartPurchase::Unavailable;
    }else if(owns_part(db,type,id))return PartPurchase::Unavailable;
    if(type==30){fitted[24]=fitted[25]=0;fitted[1]=(fitted[1]&15)|(racing_color<<4);}
    if(permanent)std::copy(fitted.begin(),fitted.end(),state_.begin()+492+current_car()*96);
    state_[10092+bit/8]|=1u<<(bit&7);write(68,unsigned((money-price)/100),4);
    return permanent?PartPurchase::Installed:PartPurchase::Stored;
}
bool SimulationState::fit_part(const CarDatabase& db,unsigned type,unsigned id){
    if(current_car()<0 || !owns_part(db,type,id))return false;
    if(type==15 || type==21 || type==25 || type==28 || type==30)return false;
    auto fitted=simulation_part_preview(db,car(current_car()),{type,id,simulation_part_price(db,type,id)});
    std::copy(fitted.begin(),fitted.end(),state_.begin()+492+current_car()*96);return true;
}
}
