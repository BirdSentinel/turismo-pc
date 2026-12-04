#include "audio_envelope.hpp"
#include <algorithm>
namespace turismo {
void AudioEnvelope::start(std::uint32_t adsr){adsr_=adsr;level_=0;enter(Phase::Attack);}
void AudioEnvelope::release(){if(phase_!=Phase::Off && phase_!=Phase::Release)enter(Phase::Release);}
void AudioEnvelope::stop(){level_=0;enter(Phase::Off);}
void AudioEnvelope::enter(Phase phase){
    phase_=phase;counter_=0;unsigned step=0,mask=127;
    switch(phase){
    case Phase::Off:increment_=0;return;
    case Phase::Attack:
        shift_=(adsr_>>10)&31;step=(adsr_>>8)&3;exponential_=(adsr_&0x8000)!=0;decreasing_=false;target_=32767;break;
    case Phase::Decay:
        shift_=(adsr_>>4)&15;exponential_=true;decreasing_=true;mask=60;
        target_=std::min<int>(((adsr_&15)+1)*2048,32767);break;
    case Phase::Sustain:
        shift_=(adsr_>>24)&31;step=(adsr_>>22)&3;exponential_=(adsr_&0x80000000u)!=0;decreasing_=(adsr_&0x40000000)!=0;break;
    case Phase::Release:
        shift_=(adsr_>>16)&31;exponential_=(adsr_&0x200000)!=0;decreasing_=true;mask=124;target_=0;break;
    }
    int delta=7-static_cast<int>(step);if(decreasing_)delta=-delta-1;
    step_=delta*(1<<std::max(0,11-static_cast<int>(shift_)));
    increment_=32768u>>std::max(0,static_cast<int>(shift_)-11);
    infinite_=(step|(shift_<<2))==mask;
}
void AudioEnvelope::tick(){
    if(phase_==Phase::Off)return;
    int delta=step_;unsigned increment=increment_;
    if(exponential_){
        if(decreasing_)delta=(delta*level_)>>15;
        else if(level_>24576){
            if(shift_<10)delta/=4;
            else if(shift_==10){delta/=2;increment/=2;}
            else increment/=4;
        }
    }
    if(!infinite_)increment=std::max(increment,1u);
    counter_+=increment;
    if(counter_<32768)return;
    counter_=0;level_=std::clamp(level_+delta,0,32767);
    if(phase_==Phase::Attack && level_==target_)enter(Phase::Decay);
    else if(phase_==Phase::Decay && level_<target_)enter(Phase::Sustain);
    else if(phase_==Phase::Release && level_==0)enter(Phase::Off);
}
}
