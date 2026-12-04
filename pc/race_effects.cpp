#include "race_effects.hpp"
#include "generated/native/audio_pitch.h"
#include "generated/native/audio_pan.h"
#include <algorithm>
#include <stdexcept>
namespace turismo {
unsigned effect_note_pitch(int note,int base){
    if(note<0 || note>65535 || base<0 || base>65535)throw std::invalid_argument("Invalid effect pitch note");
    int octave=-2,difference=note-base;
    while(difference<0){difference+=3072;--octave;}
    while(difference>=3072){difference-=3072;++octave;}
    unsigned value=audio_pitch[unsigned(difference)>>3];
    return static_cast<unsigned short>(octave>0?value<<octave:value>>-octave);
}
RaceEffects::RaceEffects(AudioMixer& mixer,const InstrumentSoundBank& bank):mixer_(mixer){
    // Bank 0's 20-byte rows are SoundEntry records, not sequencer instruments.
    // +6 is duration, +12 is note, and the complete +16 word is ADSR.
    for(auto& row:bank.instruments){effects_.push_back({row.offset,effect_note_pitch(unsigned(row.min_note)<<8,row.base_note),
        row.adsr2_and_length,row.adsr1,row.priority,row.volume,(row.reverb&1)!=0});
        samples_.push_back(std::make_shared<AdpcmSample>(bank.samples,row.offset));}
}
AudioMixer::Parameters RaceEffects::parameters(unsigned id,int volume,int pan,unsigned priority,unsigned pitch_scale) const {
    if(volume<0 || pan<0 || pan>127 || priority>255 || pitch_scale>65535)throw std::invalid_argument("Invalid effect parameters");
    const auto& effect=effects_.at(id);AudioMixer::Parameters parameters;
    int scaled=static_cast<int>((std::int64_t(volume)*effect.volume)/16384);
    parameters.left=(audio_pan[127-pan]*scaled)>>14;parameters.right=(audio_pan[pan]*scaled)>>14;
    parameters.pitch=static_cast<unsigned short>((effect.pitch*pitch_scale)/4096);
    parameters.adsr=effect.adsr;parameters.priority=priority;parameters.length=effect.length;
    parameters.reverb=effect.reverb;
    return parameters;
}
void RaceEffects::continuous(unsigned id,AudioMixer::Handle& handle,int volume,int pan,unsigned priority,unsigned pitch_scale){
    auto params=parameters(id,std::min(volume,16383),pan,priority,pitch_scale);
    if(!volume){mixer_.release(handle);handle={};return;}
    if(mixer_.valid(handle))mixer_.update(handle,params.pitch,params.left,params.right);
    else handle=mixer_.start(samples_.at(id),params);
}
AudioMixer::Handle RaceEffects::play(unsigned id,int volume,int pan,unsigned priority){
    return mixer_.start(samples_.at(id),parameters(id,volume,pan,priority,4096));
}
}
