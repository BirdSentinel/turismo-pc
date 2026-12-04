#include "simulation_audio.hpp"
#include "race_effects.hpp"
#include "generated/native/audio_pan.h"
#include <stdexcept>
namespace turismo {
namespace {
#include "generated/native/simulation_sfx.h"
}
std::vector<SimulationEffectVoice> simulation_effect_voices(const InstrumentSoundBank& bank,unsigned id,unsigned volume){
    if(id>=12 || volume>65535)throw std::out_of_range("Invalid Simulation effect or volume");
    if(bank.programs.size()<9)throw std::invalid_argument("Simulation instrument bank lacks nine music programs");
    unsigned first=0;for(unsigned i=0;i<9;++i)first+=unsigned(bank.programs[i].samples.size());
    if(first>bank.instruments.size() || bank.instruments.size()-first<12)throw std::invalid_argument("Simulation instrument bank lacks effect descriptors");
    std::vector<SimulationEffectVoice> result;
    auto add=[&](unsigned entry){const auto& effect=simulation_sfx[entry];unsigned index=first+effect.sample;const auto& sample=bank.instruments.at(index);
        int level=int(volume*effect.volume)>>7;AudioMixer::Parameters parameters;
        parameters.left=short((audio_pan[127-effect.pan]*level)>>14);parameters.right=short((audio_pan[effect.pan]*level)>>14);
        parameters.pitch=effect_note_pitch(unsigned(effect.note>=0?effect.note:sample.min_note)<<8,sample.base_note);
        parameters.adsr=sample.adsr2_and_length;parameters.length=sample.adsr1;parameters.priority=sample.priority;parameters.reverb=(sample.reverb&1)!=0;
        result.push_back({index,parameters});
    };
    // Original menu_play_sfx_gtmenu queues the right member before the left.
    if(id==8 || id==10)add(id+1);add(id);return result;
}
SimulationAudio::SimulationAudio(InstrumentSoundBank bank):bank_(std::move(bank)){
    simulation_effect_voices(bank_,0); // Validate before decoding any samples.
    for(const auto& sample:bank_.instruments)samples_.push_back(std::make_shared<AdpcmSample>(bank_.samples,sample.offset));
    mixer_.configure_reverb(4,0x1520,0x1520);
}
void SimulationAudio::play(unsigned id){for(const auto& voice:simulation_effect_voices(bank_,id))mixer_.start(samples_.at(voice.instrument),voice.parameters);if(observe_play)observe_play(id);}
void SimulationAudio::clear(){mixer_.clear();remainder_=0;}
std::vector<std::int16_t> SimulationAudio::frame(){remainder_+=44100*1001;unsigned frames=remainder_/60000;remainder_%=60000;return mixer_.render(frames);}
}
