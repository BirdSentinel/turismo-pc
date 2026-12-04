#pragma once
#include "race_effects.hpp"
#include <stdexcept>
namespace turismo {
class MenuAudio {
public:
    explicit MenuAudio(const InstrumentSoundBank& bank,int reverb_depth=0):effects_(mixer_,bank){if(reverb_depth)mixer_.configure_reverb(4,reverb_depth,reverb_depth);}
    void play(unsigned id){effects_.play(id,16384,64,0);}
    void clear(){mixer_.clear();remainder_=0;}
    std::vector<std::int16_t> race_frame(unsigned rate){if(rate!=30 && rate!=60)throw std::invalid_argument("Invalid race audio rate");return mixer_.render(44100/rate);}
    std::vector<std::int16_t> frame(){
        // US menu refresh is 60000/1001 Hz, at 44100 output samples/second.
        remainder_+=44100*1001;
        unsigned frames=remainder_/60000;remainder_%=60000;
        return mixer_.render(frames);
    }
private:
    AudioMixer mixer_;
    RaceEffects effects_;
    unsigned remainder_=0;
};
}
