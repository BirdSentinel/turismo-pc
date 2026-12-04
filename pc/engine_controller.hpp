#pragma once
#include "sound_banks.hpp"
namespace turismo {
struct EngineVoice {
    bool active=false,reverb=false;
    unsigned generation=0,sample_offset=0,adsr=0;
    std::uint16_t pitch=0;
    std::int16_t left=0,right=0;
    std::uint8_t priority=0;
};
// Original RPM-band controller, with native voice commands for the PCM mixer.
class EngineController {
public:
    explicit EngineController(std::span<const EngineSoundBank::Band>,unsigned priority=8);
    EngineController(const EngineController&)=delete;
    EngineController& operator=(const EngineController&)=delete;
    void update(unsigned rpm,int left,int right,int gain=4096);
    void stop();
    void priority(unsigned priority);
    void invalidate_voice(unsigned channel);
    const std::array<EngineVoice,2>& voices() const{return voices_;}
private:
    struct Channel {
        signed char handle=-1,index=-1,current=-1;
        char reserved=0;
        short left=0,right=0;
        unsigned short pitch=0,ssa=0;
    };
    struct State {
        EngineSoundBank::Band* bands=nullptr;
        unsigned char count=0,priority=0;
        short base_scale=0;
        unsigned short rpm=0;
        short gain=0,left=0,right=0;
        std::array<Channel,2> channels;
    } state_;
    std::vector<EngineSoundBank::Band> bands_;
    std::array<EngineVoice,2> voices_;
};
}
