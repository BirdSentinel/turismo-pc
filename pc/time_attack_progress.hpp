#pragma once
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>
namespace turismo {
struct TimeAttackResult {
    bool hifi{};
    unsigned course{},car_id{};
    std::uint32_t best_lap_ms{},total_ms{};
    std::vector<unsigned> lap_times;
};
struct TimeAttackRecordChange {unsigned mask{};int rank=-1;};
// Matches time_attack_result.c: retain earlier equal times, shift complete
// 20-byte rows and preserve the insertion row's name/reserved bytes.
inline TimeAttackRecordChange store_time_attack_result(std::span<std::uint8_t> records,const TimeAttackResult& result){
    if(records.size()!=2332 || result.course>=(result.hifi?3u:8u) || result.car_id>=344 ||
       !result.best_lap_ms || result.best_lap_ms>result.total_ms || result.total_ms==UINT32_MAX)
        throw std::invalid_argument("Invalid time attack result");
    auto table=records.subspan((result.hifi?1760:320)+result.course*180,180);
    auto time=[&](unsigned row){unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(table[row*20+4+i])<<(i*8);return value;};
    auto write=[&](unsigned row,std::uint32_t ms){for(unsigned i=0;i<4;++i)table[row*20+4+i]=static_cast<std::uint8_t>(ms>>(i*8));
        table[row*20+8]=static_cast<std::uint8_t>(result.car_id);table[row*20+9]=static_cast<std::uint8_t>(result.car_id>>8);};
    TimeAttackRecordChange change;
    if(!time(0) || result.best_lap_ms<time(0)){write(0,result.best_lap_ms);change.mask|=1;}
    if(!time(1) || result.total_ms<time(1))change.mask|=2;
    unsigned index=1;for(;index<9;++index)if(!time(index) || result.total_ms<time(index))break;
    if(index<9){
        std::copy_backward(table.begin()+index*20,table.begin()+160,table.end());
        write(index,result.total_ms);change.rank=static_cast<int>(index)-1;
    }
    return change;
}
}
