#pragma once
#include "audio_mixer.hpp"
#include "sound_banks.hpp"
#include <functional>
namespace turismo {
struct SimulationEffectVoice {unsigned instrument;AudioMixer::Parameters parameters;};
std::vector<SimulationEffectVoice> simulation_effect_voices(const InstrumentSoundBank&,unsigned id,unsigned volume=16383);
class SimulationAudio {
public:
    explicit SimulationAudio(InstrumentSoundBank);
    void play(unsigned id);
    void clear();
    std::vector<std::int16_t> frame();
    std::function<void(unsigned)> observe_play;
private:
    InstrumentSoundBank bank_;
    AudioMixer mixer_;
    std::vector<std::shared_ptr<const AdpcmSample>> samples_;
    unsigned remainder_=0;
};
}
