#pragma once
#include "system_data.hpp"
#include <fstream>
#include <optional>
namespace turismo {
// ready_sector counts sectors from the clip start through its final chunk,
// including skipped non-video sectors, so consumers can preserve CD pacing.
struct MovieFrame {std::uint32_t number{};bool last{};Bytes payload;std::uint32_t ready_sector{};};
// Sequential reader for the supplied 2048-byte STREAM.DAT sectors. Audio XA
// subheaders/payload tails are absent from this layout; this reads video only.
class MovieClipReader {
public:
    MovieClipReader(const std::filesystem::path&,SystemData::MovieClip);
    std::optional<MovieFrame> next();
private:
    std::ifstream input_;
    std::uint32_t remaining_{};
    std::uint32_t consumed_{};
    bool ended_{};
};
}
