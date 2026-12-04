#include "simulation_state.hpp"
#include "save_game.hpp"
#include "simulation_shop.hpp"
#include "simulation_trade.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" {
char g_gtmenu_owned_parts_bitfield[1064];
void parts_mark_car_owned(void*);
void parts_mark_traded_owned(void*);
int car_fitted_parts_value(void*);
turismo::Bytes reference_tables[39];
int car_db_get_table(int type){return int(reinterpret_cast<std::intptr_t>(reference_tables[type].data()));}
int is_special_race_car(unsigned short*);
const turismo::CarDatabase* reference_database;
char* car_db_get_entry(int id){return reinterpret_cast<char*>(const_cast<unsigned char*>(reference_database->row(13,id+1).data()));}
}
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void put(Bytes& state,unsigned at,unsigned value,unsigned size=4){for(unsigned i=0;i<size;++i)state[at+i]=static_cast<unsigned char>(value>>(i*8));}
template<class F> void reject_unchanged(Bytes& state,F f){auto before=state;bool failed=false;try{f();}catch(const std::exception&){failed=true;}check(failed && before==state,"Invalid purchase changed state");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and test output paths");CarDatabase db{std::filesystem::path(argv[1])};
    reference_database=&db;
    for(unsigned type=15;type<=35;++type){
        auto& table=reference_tables[type];table.resize(24);
        for(unsigned id=1;id<=db.row_count(type);++id){auto row=db.row(type,id);table.insert(table.end(),row.begin(),row.end());}
    }
    Bytes state(46048,0xa5);put(state,72,0);SimulationState game(state);game.enter();
    unsigned tested=0;
    for(unsigned id=1;id<=db.row_count(0);++id){
        auto row=db.row(0,id);if(!(row[0] || (row[1]&15)))continue;
        for(unsigned color:{0u,7u,15u}){
            std::fill_n(state.begin()+10092,1061,0);
            put(state,68,2000000000);put(state,90,0,2);put(state,88,0xffff,2);
            auto before=state;auto expected=CarSettings{};std::copy_n(row.begin(),96,expected.begin());
            expected[1]=(expected[1]&15)|(color<<4);
            std::memcpy(g_gtmenu_owned_parts_bitfield,state.data()+10092,1064);
            parts_mark_car_owned(expected.data());
            auto spec=db.row(13,expected[0]|((expected[1]&15)<<8));
            unsigned list_price=0;for(unsigned i=0;i<4;++i)list_price|=unsigned(spec[388+i])<<(8*i);
            auto offer=color==7?0u:101u;auto price=offer?offer:list_price;
            check(game.buy_car(db,id,color,offer)==CarPurchase::SelectedFirstCar,"First purchase selection");
            check(game.car(0)==expected && game.current_car()==0 && game.car_count()==1,"Purchased car configuration");
            check(game.credits()==(200000000000ull-price)/100 && game.car_price(0)==price,"Original price and cent rounding");
            check(std::equal(state.begin()+10092,state.begin()+11156,reinterpret_cast<unsigned char*>(g_gtmenu_owned_parts_bitfield)),"Owned parts differ from original C");
            check(std::equal(state.begin()+588,state.begin()+10092,before.begin()+588),"Database metadata overwrote next garage slot");
            db.specification(game.car(0));++tested;
            // Selection only restores ownership for the original special race
            // car set, even when a loaded save has no ownership bits set.
            std::fill_n(state.begin()+10092,1061,0);
            std::memcpy(g_gtmenu_owned_parts_bitfield,state.data()+10092,1064);
            auto unpacked=static_cast<unsigned short>((expected[0]|(unsigned(expected[1])<<8))-1);
            if(is_special_race_car(&unpacked))parts_mark_car_owned(expected.data());
            game.select_car(0,&db);
            check(std::equal(state.begin()+10092,state.begin()+11156,reinterpret_cast<unsigned char*>(g_gtmenu_owned_parts_bitfield)),"Special-car selection ownership differs from original C");
        }
    }
    unsigned traded=0;
    for(unsigned id=1;id<=db.row_count(0);++id){
        auto row=db.row(0,id);if(!(row[0] || (row[1]&15)))continue;
        CarSettings imported;std::copy_n(row.begin(),96,imported.begin());
        imported[90]=123;imported[91]=4;
        put(state,68,2000000000);put(state,90,0,2);put(state,88,0xffff,2);
        std::fill_n(state.begin()+10092,1064,0);
        auto before=state;
        std::memset(g_gtmenu_owned_parts_bitfield,0,1064);parts_mark_traded_owned(imported.data());
        auto cost=std::uint64_t(car_fitted_parts_value(imported.data()))+101;
        check(game.trade_price_cents(db,imported,101)==cost,"Trade quote differs from original C");
        check(game.trade_car(db,imported,101)==CarTrade::Purchased,"Trade rejected");
        check(game.current_car()==-1 && game.car_count()==1 && game.car(0)==imported && game.car_price(0)==101,"Trade altered imported record/selection/base value");
        check(game.credits()==(200000000000ull-cost)/100,"Trade charge rounding");
        check(std::equal(state.begin()+10092,state.begin()+11156,reinterpret_cast<unsigned char*>(g_gtmenu_owned_parts_bitfield)),"Trade ownership differs from original C");
        for(unsigned at=0;at<state.size();++at){
            bool changed=(at>=68 && at<72)||(at>=90 && at<96)||(at>=492 && at<588)||(at>=10092 && at<11156);
            if(!changed)check(state[at]==before[at],"Trade changed unrelated save data");
        }
        Bytes restored(46048);unpack_game_save(restored,pack_game_save(state));SimulationState reload(restored);
        check(reload.car(0)==imported && reload.car_price(0)==101 && reload.current_car()==-1,"Imported car save persistence");
        ++traded;
    }
    unsigned tuned=0;
    auto stock=db.settings("tspnn",0);
    for(unsigned type=15;type<=35;++type){
        if(type==19)continue;
        auto offers=simulation_shop_parts(db,stock,type);
        // Brake controllers have a separate original shop selector.
        if(type==17)for(unsigned id=1;id<=db.row_count(17);++id){auto row=db.row(17,id);
            if((row[10]|(unsigned(row[11])<<8))==(stock[0]|((unsigned(stock[1])&15)<<8)))offers.push_back({17,id,simulation_part_price(db,17,id)});
        }
        for(auto offer:offers){
            auto imported=simulation_part_preview(db,stock,offer);
            put(state,68,2000000000);put(state,90,1,2);put(state,88,0,2);
            std::fill_n(state.begin()+10092,1064,0);
            std::memset(g_gtmenu_owned_parts_bitfield,0,1064);parts_mark_traded_owned(imported.data());
            auto cost=std::uint64_t(car_fitted_parts_value(imported.data()))+199;
            check(game.trade_price_cents(db,imported,199)==cost,"Tuned trade quote differs from original C");
            auto first=game.car(0);
            check(game.trade_car(db,imported,199)==CarTrade::Purchased && game.current_car()==0 && game.car(0)==first && game.car(1)==imported,"Tuned trade changes existing selection/car");
            check(std::equal(state.begin()+10092,state.begin()+11156,reinterpret_cast<unsigned char*>(g_gtmenu_owned_parts_bitfield)),"Tuned trade ownership differs from original C");
            check(game.credits()==(200000000000ull-cost)/100,"Tuned trade charge");++tuned;
        }
    }
    check(tuned>20,"Missing tuned trade coverage");
    std::cout<<"PASS: "<<tuned<<" installed tuning configurations including brake controller ownership\n";
    put(state,68,0);auto poor_trade=state;
    check(game.trade_car(db,game.car(0),101)==CarTrade::InsufficientCredits && state==poor_trade,"Poor trade mutated save");
    put(state,90,100,2);auto full_trade=state;
    check(game.trade_car(db,game.car(0),101)==CarTrade::GarageFull && state==full_trade,"Trade capacity priority");
    put(state,90,1,2);put(state,68,2000000000);auto invalid=game.car(0);invalid[0]=invalid[1]=0;
    reject_unchanged(state,[&]{game.trade_car(db,invalid,101);});
    std::cout<<"PASS: "<<traded<<" imported car quotes/ownership match original C, persistence and save isolation\n";
    put(state,72,0);game.enter();
    check(game.buy_car(db,1,2,100)==CarPurchase::SelectedFirstCar,"First car");
    check(game.buy_car(db,2,3,200)==CarPurchase::Purchased,"Second car");
    auto first=game.car(0),second=game.car(1);
    check(game.current_car()==0 && game.credits()==9997,"Later purchase changes selection");
    auto save=pack_game_save(state);Bytes loaded(46048);unpack_game_save(loaded,save);SimulationState restored(loaded);restored.enter();
    check(restored.car(0)==first && restored.car(1)==second && restored.car_price(1)==200,"Trade save roundtrip");
    auto before=state;put(state,68,0);auto no_money=state;
    check(game.buy_car(db,1,0,100)==CarPurchase::InsufficientCredits && state==no_money,"Insufficient credit changed state");
    put(state,90,100,2);auto full_empty=state;
    check(game.buy_car(db,1,0,100)==CarPurchase::InsufficientCredits && state==full_empty,"Failure priority");
    put(state,68,10000);auto full=state;
    check(game.buy_car(db,1,0,100)==CarPurchase::GarageFull && state==full,"Full garage changed state");
    state=before;
    reject_unchanged(state,[&]{game.buy_car(db,0,0);});
    reject_unchanged(state,[&]{game.buy_car(db,1,16);});
    reject_unchanged(state,[&]{game.buy_car(db,db.row_count(0)+1,0);});
    auto owned=Bytes(state.begin()+10092,state.begin()+11156);
    put(state,92,10000);auto money=game.credits();
    auto code=first[0]|((first[1]&15)<<8);auto maker=db.row(13,code)[0];
    constexpr char makers[]="\0tnasmhlcvd";unsigned dealer=0;
    for(unsigned i=1;i<=10;++i)if(maker==makers[i])dealer=i;
    check(dealer!=0,"Unknown car maker in test");
    check(game.sell_current_car(db,dealer),"Sale rejected");
    check(game.car_count()==1 && game.current_car()==-1 && game.car(0)==second && game.car_price(0)==200,"Sale garage compaction");
    check(game.credits()==money+60,"Same maker sale premium");
    check(std::equal(owned.begin(),owned.end(),state.begin()+10092),"Sale removed owned parts");
    auto unselected=state;check(!game.sell_current_car(db,dealer) && state==unselected,"No selection sale");
    game.select_car(0);put(state,92,0);auto zero=state;
    check(!game.sell_current_car(db,dealer) && state==zero,"Zero value sale");
    put(state,92,10000);money=game.credits();check(game.sell_current_car(db,99) && game.credits()==money+50,"Other dealer sale");
    put(state,68,2000000000);game.buy_car(db,1,0,100);put(state,92,10000);
    check(game.sell_current_car(db,99) && game.credits()==2000000000,"Sale credit ceiling");
    put(state,90,99,2);put(state,88,0xffff,2);auto inventory_before=Bytes(state.begin()+10092,state.begin()+11156);
    std::memcpy(g_gtmenu_owned_parts_bitfield,inventory_before.data(),1064);
    auto last_expected=CarSettings{};std::copy_n(db.row(0,1).begin(),96,last_expected.begin());
    parts_mark_car_owned(last_expected.data());
    check(game.buy_car(db,1,0,100)==CarPurchase::SelectedFirstCar && game.current_car()==99 && game.car_count()==100,"Last garage slot");
    check(game.car(99)==last_expected && std::equal(state.begin()+10092,state.begin()+11156,reinterpret_cast<unsigned char*>(g_gtmenu_owned_parts_bitfield)),"Last slot damaged inventory");
    std::cout<<"PASS: "<<tested<<" stock/color inventories match original C; purchase, cent rounding, garage capacity, sale premium/compaction, persistence and atomic rejection\n";
    auto source_file=std::filesystem::path(argv[2])/"trade-source.sav";
    // The earlier capacity check deliberately leaves unused slots as sentinels.
    // Build a fully populated real garage before testing an imported save.
    for(unsigned i=0;i<100;++i){auto car=db.settings("tspnn",0);car[90]=std::uint8_t(i);car[91]=3;
        std::copy(car.begin(),car.end(),state.begin()+492+96*i);put(state,92+4*i,101+i);
    }
    write_game_save(source_file,state);auto disk_before=read_file(source_file);
    auto source=SimulationTradeSource::load(db,source_file);
    check(source.offers().size()==100,"Trade source garage size");
    for(unsigned i=0;i<100;++i){const auto& offer=source.offers()[i];
        check(offer.car==game.car(i) && offer.original_price==game.car_price(i) && offer.name==db.full_name(game.car(i)),"Source offer identity/order");
    }
    Bytes destination(46048);SimulationState buyer(destination);buyer.enter();put(destination,68,2000000000);
    auto source_before=state;
    for(unsigned i=0;i<100;++i){auto credits=buyer.credits();const auto& offer=source.offers()[i];
        check(source.buy(buyer,db,i)==CarTrade::Purchased && buyer.car(i)==offer.car,"Loaded source purchase");
        check(buyer.credits()==(std::uint64_t(credits)*100-offer.total_price)/100 && buyer.current_car()==-1,"Loaded source price/selection");
    }
    auto full_buyer=destination;
    check(source.buy(buyer,db,0)==CarTrade::GarageFull && destination==full_buyer,"Loaded source full destination");
    reject_unchanged(destination,[&]{source.buy(buyer,db,100);});
    check(state==source_before && read_file(source_file)==disk_before,"Trading modified source save");
    auto frozen=source.offers()[0].car;put(state,492,0,2);
    check(source.offers()[0].car==frozen,"Trade source does not own its snapshot");
    auto reject_source=[&](std::span<const std::uint8_t> bytes){bool rejected=false;try{SimulationTradeSource bad(db,bytes);}catch(const std::exception&){rejected=true;}check(rejected && destination==full_buyer,"Malformed trade source accepted or changed destination");};
    reject_source(pack_game_save(state)); // checksum valid, invalid car identity
    auto corrupt=disk_before;corrupt[500]^=1;reject_source(corrupt);
    reject_source(std::span(disk_before).first(disk_before.size()-1));
    corrupt.push_back(0);reject_source(corrupt);
    state=source_before;put(state,90,101,2);reject_source(pack_game_save(state));
    state=source_before;put(state,88,100,2);reject_source(pack_game_save(state));
    state=source_before;put(state,90,0,2);put(state,88,0xffff,2);
    check(SimulationTradeSource(db,pack_game_save(state)).offers().empty(),"Empty source garage");
    put(state,72,0);
    check(SimulationTradeSource(db,pack_game_save(state)).offers().empty(),"Unstarted source initialized itself");
    write_file_atomically(source_file,corrupt);
    bool file_rejected=false;try{SimulationTradeSource::load(db,source_file);}catch(const std::exception&){file_rejected=true;}
    check(file_rejected,"Oversized trade file accepted");
    write_file_atomically(source_file,disk_before);
    std::cout<<"PASS: 100-car file import/purchase, immutable source snapshot, corrupt/truncated/oversized and invalid garage rejection\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
