#pragma once
#include "formats.hpp"
#include <array>
namespace turismo {
struct XaAudioBlock {unsigned sample_rate=0;std::vector<std::int16_t> stereo;};
// Accepts complete 2336-byte Mode 2 sectors, starting with the XA subheader.
// The two channel histories persist across sectors of the selected stream.
class XaAudioDecoder {
public:
    XaAudioBlock decode(std::span<const std::uint8_t>);
    void reset(){history_={};}
private:
    std::array<std::array<int,2>,2> history_{};
};
}
