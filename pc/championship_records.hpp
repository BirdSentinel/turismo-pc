#pragma once
#include "free_run_records.hpp"
namespace turismo {
inline constexpr unsigned championship_records_offset=16580,championship_records_size=64*84;
// Original event table order differs from display order for FF/FR/lightweight.
inline unsigned championship_record_index(unsigned series,unsigned round){
    constexpr unsigned offsets[]={0,3,6,10,16,21,32,26,29,35,38,39,40,41,42,43,46,51,56,61,62,63};
    constexpr unsigned counts[]={3,3,4,6,5,5,3,3,3,3,1,1,1,1,1,3,5,5,5,1,1,1};
    if(series>=22 || round>=counts[series])throw std::out_of_range("Championship record event/round");
    return offsets[series]+round;
}
class ChampionshipRecords {
public:
    explicit ChampionshipRecords(std::span<std::uint8_t> state):state_(state){
        if(state.size()<championship_records_offset+championship_records_size)throw std::invalid_argument("Truncated championship records");
    }
    std::array<FreeRunBest,3> event(unsigned series,unsigned round)const{
        auto base=offset(series,round);std::array<FreeRunBest,3> result{};
        for(unsigned row=0;row<3;++row)result[row]={read(base+row*28+12,4),read(base+row*28+16,2)};
        return result;
    }
    unsigned store(unsigned series,unsigned round,bool final,unsigned car_id,unsigned best_lap,unsigned total){
        auto base=offset(series,round);auto previous=event(series,round);
        if(car_id>=344 || !best_lap || best_lap>total || total>0x7fffffffu)throw std::invalid_argument("Invalid championship record result");
        unsigned mask=0;const unsigned row=final?2:1;
        if(!previous[0].time || best_lap<previous[0].time){write(base+12,best_lap,4);write(base+16,car_id,2);mask|=1;}
        if(!previous[row].time || total<previous[row].time){write(base+row*28+12,total,4);write(base+row*28+16,car_id,2);mask|=2;}
        return mask;
    }
    void name(unsigned series,unsigned round,bool final,unsigned mask,std::string_view value){
        auto base=offset(series,round);
        if(mask>3 || value.size()>11 || std::any_of(value.begin(),value.end(),[](unsigned char c){return c<32 || c>126;}))throw std::invalid_argument("Invalid championship record name");
        auto copy=[&](unsigned at){std::copy(value.begin(),value.end(),state_.begin()+at);state_[at+value.size()]=0;};
        if(mask&1)copy(base);if(mask&2)copy(base+(final?2:1)*28);
        if(mask && state_.size()>=free_run_name_offset+12)copy(free_run_name_offset);
    }
private:
    std::span<std::uint8_t> state_;
    static unsigned offset(unsigned series,unsigned round){return championship_records_offset+84*championship_record_index(series,round);}
    unsigned read(unsigned at,unsigned count)const{unsigned result=0;for(unsigned i=0;i<count;++i)result|=unsigned(state_[at+i])<<(i*8);return result;}
    void write(unsigned at,unsigned value,unsigned count){for(unsigned i=0;i<count;++i)state_[at+i]=std::uint8_t(value>>(i*8));}
};
}
