#include "simulation_shop.hpp"
#include <stdexcept>
#include <algorithm>
namespace turismo {
namespace {
struct ShopPageEntry {std::string_view name;unsigned kind,maker;};
struct ShopSelector {unsigned kind,type,stage;};
#include "generated/native/simulation_shop_pages.hpp"
unsigned read(std::span<const std::uint8_t> row,unsigned at,unsigned count){
    if(at>row.size() || count>row.size()-at)throw std::invalid_argument("Truncated tuning part");
    unsigned value=0;for(unsigned i=0;i<count;++i)value|=unsigned(row[at+i])<<(i*8);return value;
}
struct Filter {unsigned car,flag;};
Filter filter(unsigned type){
    switch(type){
    case 30:return {14,~0u};case 16:return {4,3};case 33:return {54,56};case 23:return {50,1};
    case 18:return {6,8};case 26:case 20:case 24:return {16,18};
    case 15:case 21:case 28:return {16,~0u};case 27:return {16,19};case 35:return {26,43};
    case 25:return {2,~0u};case 22:case 29:case 31:case 32:case 34:return {4,6};
    case 17:case 19:return {~0u,~0u};
    default:throw std::invalid_argument("Invalid tuning part category");
    }
}
}
unsigned simulation_part_price(const CarDatabase& db,unsigned type,unsigned id){
    unsigned at;
    switch(type){
    case 17:case 30:at=16;break;case 33:at=60;break;case 23:at=56;break;case 18:at=12;break;
    case 26:at=24;break;case 35:at=44;break;case 25:at=4;break;
    case 15:case 20:case 21:case 24:case 27:case 28:at=20;break;
    case 16:case 22:case 29:case 31:case 32:case 34:at=8;break;
    case 19:return 0;
    default:throw std::invalid_argument("Invalid tuning part category");
    }
    return read(db.row(type,id),at,4);
}
std::vector<SimulationPartOffer> simulation_shop_parts(const CarDatabase& db,const CarSettings& car,unsigned type){
    auto match=filter(type);unsigned base=read(car,0,2)&4095;
    std::vector<SimulationPartOffer> offers;if(!base || match.car==~0u)return offers;
    (void)db.row(13,base);
    for(unsigned id=1;id<=db.row_count(type);++id){auto row=db.row(type,id);
        if(read(row,match.car,2)==base && (match.flag==~0u || read(row,match.flag,1)!=255))
            offers.push_back({type,id,simulation_part_price(db,type,id)});
    }
    return offers;
}
std::optional<SimulationShopPage> simulation_shop_page(const CarDatabase& db,const CarSettings& car,std::string_view page){
    std::string name(page);for(auto& c:name)if(c>='A' && c<='Z')c+=32;
    const ShopPageEntry* entry=nullptr;for(const auto& item:shop_pages)if(item.name==name){entry=&item;break;}if(!entry)return {};
    SimulationShopPage result{entry->kind,{}};unsigned base=read(car,0,2)&4095;if(!base)return result;
    constexpr char makers[]=" tnasmhlcvd";
    if(entry->maker>=sizeof(makers)-1 || db.row(13,base)[0]!=makers[entry->maker])return result;
    for(auto selection:shop_selectors)if(selection.kind==entry->kind){
        auto f=filter(selection.type);unsigned stage_at=f.flag;
        if(selection.type==17){f.car=10;f.flag=8;stage_at=~0u;}
        if(selection.type==16){f.flag=~0u;stage_at=~0u;}
        if(selection.type==20)stage_at=~0u;
        if(selection.type==25)stage_at=1;
        for(unsigned id=1;id<=db.row_count(selection.type);++id){auto row=db.row(selection.type,id);
            if(read(row,f.car,2)!=base || (f.flag!=~0u && read(row,f.flag,1)==255) || (stage_at!=~0u && read(row,stage_at,1)!=selection.stage))continue;
            auto price=simulation_part_price(db,selection.type,id);if(!price)continue;
            result.offer=SimulationPartOffer{selection.type,id,price};break;
        }break;
    }return result;
}
CarSettings simulation_part_preview(const CarDatabase& db,const CarSettings& car,const SimulationPartOffer& offer){
    auto f=filter(offer.type);if(offer.type==17)f.car=10;
    auto row=db.row(offer.type,offer.id);unsigned base=read(car,0,2)&4095;
    if(f.car==~0u || !base || read(row,f.car,2)!=base)throw std::invalid_argument("Part does not fit preview car");
    CarSettings result=car;unsigned slot=(offer.type-13)*2;
    result[slot]=offer.id&255;result[slot+1]=offer.id>>8;
    if(offer.type==27)result[44]=result[45]=0;
    if(offer.type==35)result[28]=result[29]=0;
    auto byte=[&](unsigned at){return read(row,at,1);};
    auto scale=[&](unsigned low,unsigned high,unsigned value,unsigned steps){int range=int(high)-int(low);if(!range)return 0;int step=(int(value)-int(low))*(int(steps)-1)/range;if(step<0)step=0;if(step>=int(steps))step=int(steps)-1;return step;};
    auto set=[&](unsigned target,unsigned source){result[target]=byte(source);};
    switch(offer.type){
    case 17:set(64,0);set(77,1);result[74]=scale(byte(2),byte(3),byte(0),byte(4));result[87]=scale(byte(5),byte(6),byte(1),byte(7));break;
    case 23:for(unsigned i=0;i<16;++i)set(46+i,2+i);break;
    case 30:set(65,8);set(78,9);break;
    case 31:set(66,0);result[75]=scale(byte(2),byte(3),byte(0),byte(1));break;
    case 32:set(79,0);result[88]=scale(byte(2),byte(3),byte(0),byte(1));break;
    case 33:
        for(unsigned i=0;i<7;++i){set(67+i,10+i);set(80+i,17+i);}
        result[76]=scale(byte(30),byte(31),byte(13),byte(38));result[89]=scale(byte(45),byte(46),byte(20),byte(53));break;
    case 35:set(63,16);break;
    }
    return result;
}
}
