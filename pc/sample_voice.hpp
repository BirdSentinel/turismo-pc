#pragma once
#include "adpcm.hpp"
#include "audio_envelope.hpp"
namespace turismo {
int interpolate_audio(const std::array<std::int16_t,4>& history,unsigned fraction);
class SampleVoice {
public:
    SampleVoice(std::shared_ptr<const AdpcmSample>,std::uint32_t adsr);
    void parameters(unsigned pitch,int left,int right);
    std::array<std::int16_t,2> next();
    void release(){envelope_.release();}
    void stop(){envelope_.stop();}
    bool active() const{return envelope_.phase()!=AudioEnvelope::Phase::Off;}
    std::uint64_t consumed_samples() const{return consumed_;}
private:
    AdpcmDecoder decoder_;
    AudioEnvelope envelope_;
    std::array<std::int16_t,4> history_{};
    unsigned phase_=0,pitch_=4096;
    int left_=0,right_=0;
    std::uint64_t consumed_=0;
};
}
