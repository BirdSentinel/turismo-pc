#pragma once
#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

namespace turismo {
using Bytes = std::vector<std::uint8_t>;
// The disc's file names are case-insensitive. On case-sensitive file systems
// (Linux, SteamOS) this finds an existing file whose name differs only in
// case, e.g. car.dat for CAR.DAT; it returns the path unchanged when the path
// exists or nothing matches. On Windows it is the identity.
std::filesystem::path resolve_data_path(const std::filesystem::path& path);
Bytes read_file(const std::filesystem::path& path);
Bytes decompress_lz(std::span<const std::uint8_t> input, std::size_t size);
Bytes unpack_gtzip(std::span<const std::uint8_t> input);
struct Image {
    int width{}, height{};
    std::vector<std::uint32_t> pixels; // ARGB8888
};
// preserve_ps1_alpha: alpha 0 = transparent zero texel, 128 = STP bit,
// 255 = opaque. This is metadata for native primitive compositing, not a
// conventional source-alpha blend factor.
Image decode_tim(std::span<const std::uint8_t> input, unsigned palette = 0, bool preserve_ps1_alpha = false);
struct ArchiveEntry { std::uint32_t offset, stored_size, size; };
class Archive {
public:
    explicit Archive(Bytes bytes);
    const std::vector<ArchiveEntry>& entries() const { return entries_; }
    Bytes extract(std::size_t index) const;
private:
    Bytes bytes_;
    std::vector<ArchiveEntry> entries_;
    bool compressed_{};
};
}
