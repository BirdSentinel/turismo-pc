#pragma once
#include "system_data.hpp"
#include "xa_resampler.hpp"
#include <fstream>
namespace turismo {
// Movie audio shares the CD timeline with video: 150 sectors per second.
// Complete STREAM.XA sectors preserve the channel-7 XA subheaders and tails.
class MovieAudio {
public:
    MovieAudio(const std::filesystem::path&,SystemData::MovieClip);
    std::vector<std::int16_t> render(unsigned frames);
private:
    bool next();
    std::ifstream input_;
    XaAudioDecoder decoder_;
    XaResampler resampler_;
    std::uint32_t remaining_=0,consumed_=0;
    std::uint64_t clock_=0,start_=0;
    std::vector<std::int16_t> pending_;
};
}
