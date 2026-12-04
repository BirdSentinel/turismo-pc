#include "sequence_timeline.hpp"
#include "generated/native/sequence_velocity.h"
#include <limits>
#include <stdexcept>
namespace turismo {
unsigned SequenceTimeline::byte(std::size_t& p){if(p>=data_.size())throw std::runtime_error("Truncated sequence command");return data_[p++];}
unsigned SequenceTimeline::variable(std::size_t& p){
    unsigned value=0;
    for(unsigned i=0;i<5;++i){auto b=byte(p);
        if(value>(unsigned(INT32_MAX)-(b&127))/128)throw std::runtime_error("Sequence delta overflow");
        value=value*128+(b&127);if(!(b&128))return value;}
    throw std::runtime_error("Unterminated sequence delta");
}
SequenceTimeline::SequenceTimeline(const SequenceBank& bank,unsigned sequence,unsigned rate,unsigned master):data_(bank.bytes().begin(),bank.bytes().end()){
    if(!rate || rate>65535 || master>0x4000)throw std::invalid_argument("Invalid sequence clock/volume");
    const auto& header=bank.sequences().at(sequence);tempo_=header.tempo;step_=480000000/rate;accumulator_=step_;
    volume_=static_cast<unsigned>((std::uint64_t(master)*header.volume)>>14);
    for(unsigned i=0;i<16;++i){auto& t=tracks_[i];t.position=header.tracks[i];t.current_volume=volume_;
        if(t.position)t.delta=variable(*t.position);}
}
std::vector<SequenceTimeline::Note> SequenceTimeline::tick(){
    const auto saved_tracks=tracks_;const auto saved_tempo=tempo_,saved_ticks=ticks_;const auto saved_acc=accumulator_;
    try{
        ticks_=accumulator_>0?static_cast<unsigned>((accumulator_+tempo_-1)/tempo_):0;
        accumulator_-=std::int64_t(ticks_)*tempo_;accumulator_+=step_;
        std::vector<Note> notes;unsigned budget=100000;
        for(unsigned i=0;i<16;++i){auto& t=tracks_[i];if(!t.position)continue;auto p=*t.position;t.delta-=ticks_;
            auto loop=[&](unsigned count){if(t.stack==3)throw std::runtime_error("Sequence loop stack overflow");
                ++t.stack;t.loop_count[t.stack]=count;t.loop_position[t.stack]=p;};
            while(t.delta<=0){
                if(!budget--)throw std::runtime_error("Sequence has no timed progress");
                auto command=byte(p);
                if(command&128){auto velocity=byte(p),duration=variable(p);
                    if(velocity>127)throw std::runtime_error("Invalid sequence velocity");
                    auto gate=std::int64_t(duration)+ticks_+t.delta;
                    if(gate<INT32_MIN || gate>INT32_MAX)throw std::runtime_error("Sequence gate overflow");
                    notes.push_back({i,command&127,velocity,t.program,t.current_volume,t.pan,t.pitch,int(gate)});
                }else if(command&64)t.pitch=int(((command&63)<<8)|byte(p))-8192;
                else if(command&32)loop((command&31)+1);
                else switch(command){
                    case 0:t.position.reset();break;
                    case 1:{auto count=byte(p);loop(count);break;}
                    case 2:
                        if(t.stack<0)throw std::runtime_error("Sequence loop stack underflow");
                        if(t.loop_count[t.stack]){if(t.loop_count[t.stack]!=255)--t.loop_count[t.stack];p=t.loop_position[t.stack];}
                        else --t.stack;
                        break;
                    case 3:t.program=byte(p);break;
                    case 4:{auto v=byte(p);if(v>127)throw std::runtime_error("Invalid sequence volume");
                        t.volume=sequence_velocity[v];t.current_volume=(volume_*t.volume)>>14;break;}
                    case 5:t.pan=byte(p);break;
                    case 6:{auto a=byte(p),b=byte(p),c=byte(p);tempo_=(a<<16)|(b<<8)|c;
                        if(!tempo_)throw std::runtime_error("Zero sequence tempo");break;}
                    default:break; // Original reserved commands consume only their following delta.
                }
                if(!t.position)break;
                t.delta+=variable(p);if(t.delta>INT32_MAX)throw std::runtime_error("Sequence delta overflow");
            }
            if(t.position)t.position=p;
        }
        return notes;
    }catch(...){tracks_=saved_tracks;tempo_=saved_tempo;ticks_=saved_ticks;accumulator_=saved_acc;throw;}
}
}
