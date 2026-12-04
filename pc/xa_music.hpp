#pragma once
#include "system_data.hpp"
#include "xa_audio.hpp"
#include <fstream>
#include <optional>

namespace turismo {
// Reads complete original music sectors, bounded by the SYSTEM.DAT directory.
// Output remains at the source rate; resampling/mixing is a separate stage.
class XaMusicReader {
public:
    XaMusicReader(const std::filesystem::path&,std::span<const SystemData::MusicTrack>);
    void play(unsigned track,bool loop);
    void stop();
    bool playing() const{return track_.has_value();}
    std::optional<XaAudioBlock> next();
private:
    std::ifstream file_;
    std::vector<SystemData::MusicTrack> tracks_;
    XaAudioDecoder decoder_;
    std::optional<unsigned> track_;
    std::uint64_t cursor_=0;
    unsigned sector_bytes_=0;
    bool loop_=false;
};
}
