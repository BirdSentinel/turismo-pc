#pragma once
#include <cstdint>
namespace turismo {
// Per-sample native ADSR gain, clocked at 44,100 Hz by the audio mixer.
class AudioEnvelope {
public:
    enum class Phase {Off,Attack,Decay,Sustain,Release};
    void start(std::uint32_t adsr);
    void release();
    void stop();
    void tick();
    int level() const{return level_;}
    Phase phase() const{return phase_;}
private:
    void enter(Phase phase);
    Phase phase_=Phase::Off;
    std::uint32_t adsr_=0;
    unsigned counter_=0,increment_=0,shift_=0;
    int step_=0,level_=0,target_=0;
    bool exponential_=false,decreasing_=false,infinite_=false;
};
}
