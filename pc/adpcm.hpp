#pragma once
#include "sound_banks.hpp"
#include <memory>
namespace turismo {
struct AdpcmSample {
    Bytes blocks;
    std::size_t loop_block=0;
    bool repeat=false;
    explicit AdpcmSample(std::span<const std::uint8_t> bank,std::size_t offset);
};
// Native sample decoder, with independent history for each playing voice.
// Looping decodes the compressed blocks again with continuous history.
class AdpcmDecoder {
public:
    explicit AdpcmDecoder(std::shared_ptr<const AdpcmSample> sample);
    std::int16_t next();
    void reset();
    bool ended() const{return ended_;}
private:
    std::shared_ptr<const AdpcmSample> sample_;
    std::array<std::int16_t,28> decoded_{};
    std::size_t block_=0;
    unsigned position_=28;
    int previous_=0,older_=0;
    bool ended_=false;
};
}
