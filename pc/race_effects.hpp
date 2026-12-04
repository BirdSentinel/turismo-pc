#pragma once
#include "audio_mixer.hpp"
namespace turismo {
unsigned effect_note_pitch(int note,int base);
class RaceEffects {
public:
    struct Effect {unsigned offset,pitch,adsr,length,priority;int volume;bool reverb;};
    RaceEffects(AudioMixer&,const InstrumentSoundBank&);
    const Effect& effect(unsigned id) const{return effects_.at(id);}
    void continuous(unsigned id,AudioMixer::Handle&,int volume,int pan,unsigned priority,unsigned pitch_scale=4096);
    AudioMixer::Handle play(unsigned id,int volume,int pan,unsigned priority);
private:
    AudioMixer& mixer_;
    std::vector<Effect> effects_;
    std::vector<std::shared_ptr<const AdpcmSample>> samples_;
    AudioMixer::Parameters parameters(unsigned id,int volume,int pan,unsigned priority,unsigned pitch_scale) const;
};
}
