#pragma once
#include "sequence_instruments.hpp"
namespace turismo {
// Native PCM sequencer. A zero reverb depth provides dry output for comparison.
class SequencePlayer {
public:
    SequencePlayer(SequenceBank,InstrumentSoundBank,int reverb_depth=0);
    void play(unsigned sequence);
    // Replace song data while retaining the shared voice pool and audio clock.
    void play(SequenceBank bank,unsigned sequence);
    void stop();
    std::vector<std::int16_t> render(unsigned frames);
    unsigned active_voices()const{return mixer_.active_count();}
private:
    struct Slot {
        AudioMixer::Handle handle;
        SequenceTimeline::Note note{};
        unsigned instrument=0;
        std::int64_t gate=0;
        bool orphan=false;
    };
    SequenceBank sequences_;
    InstrumentSoundBank instruments_;
    std::vector<std::shared_ptr<const AdpcmSample>> samples_;
    std::unique_ptr<SequenceTimeline> timeline_;
    AudioMixer mixer_;
    std::array<Slot,25> slots_{};
    unsigned last_slot_=0,phase_=0;
    void tick();
};
}
