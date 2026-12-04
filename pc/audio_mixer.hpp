#pragma once
#include "sample_voice.hpp"
#include "audio_reverb.hpp"
namespace turismo {
class AudioMixer {
public:
    struct Handle {const AudioMixer* owner=nullptr;unsigned slot=24;std::uint64_t generation=0;};
    struct Parameters {unsigned pitch=4096;int left=0,right=0;std::uint32_t adsr=0x3000f;unsigned priority=8;bool reserved=false;unsigned length=0;bool reverb=false;};
    AudioMixer()=default;
    AudioMixer(const AudioMixer&)=delete;
    AudioMixer& operator=(const AudioMixer&)=delete;
    Handle start(std::shared_ptr<const AdpcmSample>,const Parameters&);
    bool valid(Handle) const;
    void update(Handle,unsigned pitch,int left,int right);
    void release(Handle);
    void priority(Handle,unsigned priority);
    void stop(Handle);
    void clear();
    void configure_reverb(unsigned preset,int left_depth,int right_depth);
    unsigned active_count() const;
    std::vector<std::int16_t> render(unsigned frames);
private:
    struct Slot {std::unique_ptr<SampleVoice> voice;std::uint64_t generation=0;unsigned priority=0;bool reserved=false;
        unsigned pitch=0,timer=0,elapsed=0;bool expired=false,reverb=false;};
    std::array<Slot,24> slots_;
    unsigned last_=23;
    unsigned tick_phase_=0;
    std::unique_ptr<AudioReverb> reverb_;
};
}
