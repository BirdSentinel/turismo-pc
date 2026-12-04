#pragma once
#include "sequence_bank.hpp"
namespace turismo {
class SequenceTimeline {
public:
    struct Track {
        std::optional<std::size_t> position;
        std::int64_t delta=0;
        unsigned volume=0x4000,current_volume=0,program=0,pan=0;
        int pitch=0,stack=-1;
        std::array<std::size_t,4> loop_position{};
        std::array<unsigned,4> loop_count{};
    };
    struct Note {
        unsigned track,note,velocity,program,volume,pan;
        int pitch,gate;
        bool operator==(const Note&)const=default;
    };
    SequenceTimeline(const SequenceBank&,unsigned sequence,unsigned rate,unsigned master_volume=0x4000);
    std::vector<Note> tick();
    const std::array<Track,16>& tracks()const{return tracks_;}
    unsigned tempo()const{return tempo_;}
    unsigned ticks()const{return ticks_;}
    std::int64_t accumulator()const{return accumulator_;}
private:
    Bytes data_;
    std::array<Track,16> tracks_{};
    unsigned tempo_=0,step_=0,ticks_=0,volume_=0;
    std::int64_t accumulator_=0;
    unsigned byte(std::size_t&);
    unsigned variable(std::size_t&);
};
}
