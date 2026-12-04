#pragma once
#include "time_attack_progress.hpp"
#include <array>
#include <string>
#include <string_view>
namespace turismo {
// US save block: 21 pairs of 28-byte RecordEntry, immediately after license
// rankings. Keep the original names/reserved bytes and separate Arcade data.
inline constexpr unsigned free_run_records_offset=21956,free_run_records_size=21*56;
// Transient name buffer in the US shared state, after the two replay buffers.
inline constexpr unsigned free_run_name_offset=45960;
struct FreeRunBest {std::uint32_t time{};unsigned car_id{};};
class FreeRunRecords {
public:
    explicit FreeRunRecords(std::span<std::uint8_t> state):records_(state),state_(state){
        if(state.size()<free_run_records_offset+free_run_records_size)throw std::invalid_argument("Truncated Simulation records");
        records_=state.subspan(free_run_records_offset,free_run_records_size);
    }
    std::array<FreeRunBest,2> course(unsigned index)const{
        if(index>=21)throw std::out_of_range("Simulation record course");
        std::array<FreeRunBest,2> result{};
        for(unsigned row=0;row<2;++row){auto at=index*56+row*28;result[row]={read(at+12,4),read(at+16,2)};}
        return result;
    }
    unsigned store(const TimeAttackResult& result){
        if(result.hifi || result.course>=21 || result.car_id>=344 || !result.best_lap_ms || result.best_lap_ms>result.total_ms || result.total_ms>0x7fffffffu)
            throw std::invalid_argument("Invalid Simulation Time Trial result");
        auto best=course(result.course);unsigned mask=0;
        for(unsigned row=0;row<2;++row){auto value=row?result.total_ms:result.best_lap_ms;
            if(!best[row].time || value<best[row].time){auto at=result.course*56+row*28;write(at+12,value,4);write(at+16,result.car_id,2);mask|=1u<<row;}}
        return mask;
    }
    std::string last_name()const{
        if(state_.size()<free_run_name_offset+12)return {};
        auto name=state_.subspan(free_run_name_offset,11);auto end=std::find(name.begin(),name.end(),0);
        if(std::any_of(name.begin(),end,[](unsigned char c){return c<32 || c>126;}))return {};
        return std::string(name.begin(),end);
    }
    void name(unsigned course,unsigned mask,std::string_view name){
        if(course>=21 || mask>3 || name.size()>11 || std::any_of(name.begin(),name.end(),[](unsigned char c){return c<32 || c>126;}))throw std::invalid_argument("Invalid Simulation record name");
        auto write=[&](auto destination){std::copy(name.begin(),name.end(),destination.begin());destination[name.size()]=0;};
        for(unsigned row=0;row<2;++row)if(mask&(1u<<row))write(records_.subspan(course*56+row*28,12));
        if(mask && state_.size()>=free_run_name_offset+12)write(state_.subspan(free_run_name_offset,12));
    }
private:
    std::span<std::uint8_t> records_;
    std::span<std::uint8_t> state_;
    unsigned read(unsigned at,unsigned count)const{unsigned value=0;for(unsigned i=0;i<count;++i)value|=unsigned(records_[at+i])<<(i*8);return value;}
    void write(unsigned at,unsigned value,unsigned count){for(unsigned i=0;i<count;++i)records_[at+i]=std::uint8_t(value>>(i*8));}
};
}
