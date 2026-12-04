#pragma once
#include "sequence_timeline.hpp"
#include "sound_banks.hpp"
#include "audio_mixer.hpp"
namespace turismo {
struct SequenceVoice {
    unsigned instrument=0;
    AudioMixer::Parameters parameters;
    bool reverb=false;
};
// Select every program layer whose inclusive key range contains the note.
std::vector<SequenceVoice> sequence_voices(const InstrumentSoundBank&,const SequenceTimeline::Note&);
}
