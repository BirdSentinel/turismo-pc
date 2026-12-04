#include "setup_page_values.hpp"
#include <stdexcept>
namespace {
#define setup_value_to_level native_setup_page_value_to_level
#include "../src/GTMAIN/setup_value_to_level.c"
#undef setup_value_to_level
unsigned word(std::span<const std::uint8_t> bytes,unsigned offset){return bytes[offset]|(unsigned(bytes[offset+1])<<8);}
}
namespace turismo {
std::array<SetupPageValue,9> setup_page_values(const CarDatabase& db,const CarSettings& car){
    const auto spec=db.specification(car);const auto enabled=car_setup_enabled(db,car);
    std::array<SetupPageValue,9> rows{};
    for(unsigned i=0;i<9;++i)rows[i].enabled=enabled[i];
    auto pair=[&](unsigned row,unsigned front,unsigned rear){
        rows[row].values[0]=spec[front];rows[row].values[1]=spec[rear];};
    pair(0,0x6e,0x7a);pair(1,0x116,0x117);pair(3,0x6c,0x6d);pair(8,0x88,0x89);
    // US setup_load_suspension/stabilizer_west/brake convert actual spec
    // values back to the fitted part's one-based displayed adjustment level.
    auto level=[&](unsigned table,unsigned slot,unsigned min,unsigned max,unsigned levels,unsigned value){
        auto id=word(car,slot);if(!id)return short(0);auto part=db.row(table,id);
        return static_cast<short>(native_setup_page_value_to_level(part[min],part[max],spec[value],part[levels])+1);};
    rows[2].values[0]=level(33,40,30,31,38,0x73);rows[2].values[1]=level(33,40,45,46,53,0x7f);
    rows[4].values[0]=level(31,36,2,3,1,0x6f);rows[4].values[1]=level(32,38,2,3,1,0x7b);
    rows[5].values[0]=level(17,8,2,3,4,0x2e);rows[5].values[1]=level(17,8,5,6,7,0x2f);
    rows[6].count=1;auto turbo=word(car,44);if(turbo)rows[6].values[0]=static_cast<short>(int(car[63])-db.row(35,turbo)[23]+1);
    auto gears=spec[42];if(gears>7)throw std::runtime_error("Invalid setup summary gear count");
    rows[7].count=gears+1;
    for(unsigned i=0;i<gears;++i)rows[7].values[i]=static_cast<short>(word(spec,26+i*2));
    rows[7].values[gears]=static_cast<short>(word(spec,40));
    return rows;
}
}
