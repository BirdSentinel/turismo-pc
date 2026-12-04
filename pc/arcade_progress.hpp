#pragma once
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>
namespace turismo {
struct ArcadeRaceResult {
    unsigned course{},difficulty{},car_class{},car_id{},rank{};
    std::uint32_t best_lap_ms{},total_ms{};
    std::vector<unsigned> lap_times;
};
// Original US Arcade block: eight pairs of 20-byte TimeRecords and,
// at byte 2300, eight sets of four class-specific completion flags.
inline bool arcade_ending_unlocked(std::span<const std::uint8_t> records){
    if(records.size()!=2332)throw std::invalid_argument("Invalid Arcade progress block");
    for(unsigned course=0;course<8;++course)for(unsigned category=0;category<3;++category)
        if(records[2300+course*4+category]<2)return false;
    return true;
}
inline unsigned store_arcade_result(std::span<std::uint8_t> records,const ArcadeRaceResult& result,bool* ending=nullptr){
    if(records.size()!=2332 || result.course>=8 || result.difficulty>=3 ||
       result.car_class>=3 || result.car_id>=344 || result.rank>=6 ||
       !result.best_lap_ms || result.best_lap_ms>result.total_ms || result.total_ms==UINT32_MAX)
        throw std::invalid_argument("Invalid Arcade race result");
    bool was_unlocked=arcade_ending_unlocked(records);
    unsigned mask=0;
    auto update=[&](unsigned offset,std::uint32_t time,unsigned bit){
        std::uint32_t previous=0;
        for(unsigned i=0;i<4;++i)previous|=std::uint32_t(records[offset+4+i])<<(8*i);
        if(previous && time>=previous)return;
        for(unsigned i=0;i<4;++i)records[offset+4+i]=static_cast<std::uint8_t>(time>>(8*i));
        records[offset+8]=static_cast<std::uint8_t>(result.car_id);
        records[offset+9]=static_cast<std::uint8_t>(result.car_id>>8);
        mask|=bit;
    };
    update(result.course*40,result.best_lap_ms,1);
    update(result.course*40+20,result.total_ms,2);
    if(result.rank==0)records[2300+result.course*4+result.car_class]|=1u<<result.difficulty;
    if(ending)*ending=result.rank==0 && !was_unlocked && arcade_ending_unlocked(records);
    return mask;
}
}
