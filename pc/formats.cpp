#include "formats.hpp"
#include <cctype>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <limits>

namespace turismo {
namespace {
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
std::uint16_t u16(std::span<const std::uint8_t> data, std::size_t offset) {
    require(offset <= data.size() && data.size() - offset >= 2, "Truncated uint16");
    return data[offset] | (std::uint16_t(data[offset+1]) << 8);
}
std::uint32_t u32(std::span<const std::uint8_t> data, std::size_t offset) {
    return u16(data, offset) | (std::uint32_t(u16(data, offset+2)) << 16);
}
constexpr std::size_t max_asset = 256 * 1024 * 1024;
std::uint32_t rgb555(std::uint16_t color, bool preserve_ps1_alpha) {
    auto expand = [](unsigned x) { return (x << 3) | (x >> 2); };
    // Opaque decoding is appropriate for the boot background. Primitive
    // rendering will need PS1 zero-color and STP blending separately.
    auto alpha = preserve_ps1_alpha ? (color == 0 ? 0u : (color & 0x8000) ? 0x80000000u : 0xff000000u) : 0xff000000u;
    return alpha | (expand(color & 31) << 16) |
           (expand((color >> 5) & 31) << 8) | expand((color >> 10) & 31);
}
}
std::filesystem::path resolve_data_path(const std::filesystem::path& path) {
#ifdef _WIN32
    return path;
#else
    std::error_code error;
    if (path.empty() || std::filesystem::exists(path, error)) return path;
    auto name = path.filename();
    if (name.empty() || name == "." || name == "..") return path;
    auto parent = path.parent_path();
    if (parent != path) parent = resolve_data_path(parent);
    auto same = [](const std::string& a, const std::string& b) {
        if (a.size() != b.size()) return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i]))) return false;
        return true;
    };
    const auto wanted = name.string();
    for (std::filesystem::directory_iterator it(parent.empty() ? std::filesystem::path(".") : parent, error), end; !error && it != end; it.increment(error))
        if (same(it->path().filename().string(), wanted)) return parent.empty() ? it->path().filename() : parent / it->path().filename();
    return parent / name;
#endif
}
Bytes read_file(const std::filesystem::path& requested) {
    const auto path = resolve_data_path(requested);
    std::ifstream stream(path, std::ios::binary | std::ios::ate);
    if (!stream) throw std::runtime_error("Cannot open " + path.string());
    auto size = stream.tellg();
    require(size >= 0 && static_cast<std::uint64_t>(size) <= max_asset, "File too large");
    Bytes result(static_cast<std::size_t>(size));
    stream.seekg(0);
    if (!result.empty() && !stream.read(reinterpret_cast<char*>(result.data()), size))
        throw std::runtime_error("Cannot read " + path.string());
    return result;
}
Bytes decompress_lz(std::span<const std::uint8_t> input, std::size_t size) {
    require(size <= max_asset, "LZ output too large");
    Bytes output;
    output.reserve(size);
    std::size_t pos = 0;
    auto next = [&]() {
        require(pos < input.size(), "Truncated LZ token");
        return input[pos++];
    };
    while (output.size() < size) {
        unsigned flags = next();
        for (unsigned bit = 0; bit < 8 && output.size() < size; ++bit) {
            if (flags & (1u << bit)) {
                std::size_t count = next() + 3u;
                unsigned code = next();
                std::size_t distance = code & 128 ? (((code & 127) << 8) | next()) + 1u : code + 1u;
                require(distance <= output.size(), "LZ reference precedes output");
                require(count <= size - output.size(), "LZ reference exceeds output");
                for (std::size_t i = 0; i < count; ++i)
                    output.push_back(output[output.size() - distance]);
            } else output.push_back(next());
        }
    }
    return output;
}
Bytes unpack_gtzip(std::span<const std::uint8_t> input) {
    require(input.size() >= 16 && std::memcmp(input.data(), "@(#)GT-ZIP", 10) == 0, "Invalid GT-ZIP");
    return decompress_lz(input.subspan(16), u32(input, 12));
}
Image decode_tim(std::span<const std::uint8_t> input, unsigned palette, bool preserve_ps1_alpha) {
    require(u32(input, 0) == 0x10, "Invalid TIM magic");
    auto flags = u32(input, 4), mode = flags & 7u;
    require(mode <= 3, "Unsupported TIM mode");
    std::size_t pos = 8;
    std::vector<std::uint16_t> colors;
    if (flags & 8) {
        auto block_size = u32(input, pos);
        require(block_size >= 12 && block_size <= input.size() - pos, "Invalid TIM CLUT block");
        auto count = std::size_t(u16(input, pos + 8)) * u16(input, pos + 10);
        require(count <= (block_size - 12) / 2, "TIM CLUT size mismatch");
        for (std::size_t i = 0; i < count; ++i) colors.push_back(u16(input, pos + 12 + i*2));
        pos += block_size;
    }
    auto block_size = u32(input, pos);
    require(block_size >= 12 && block_size <= input.size() - pos, "Invalid TIM pixel block");
    auto words = u16(input, pos + 8), height = u16(input, pos + 10);
    auto stride = std::size_t(words) * 2;
    require(stride * height <= block_size - 12, "TIM pixel size mismatch");
    auto width = mode == 0 ? words * 4 : mode == 1 ? words * 2 : mode == 2 ? words : words * 2 / 3;
    require(width > 0 && height > 0 && width <= 4096 && height <= 4096, "Invalid TIM dimensions");
    unsigned palette_size = mode == 0 ? 16 : mode == 1 ? 256 : 0;
    auto palette_base = std::uint64_t(palette) * palette_size;
    if (palette_size) require(palette_base + palette_size <= colors.size(), "Missing TIM palette");
    Image out{width, height, std::vector<std::uint32_t>(std::size_t(width) * height)};
    for (int y = 0; y < height; ++y) {
        auto row = pos + 12 + std::size_t(y) * stride;
        for (int x = 0; x < width; ++x) {
            std::uint32_t color;
            if (mode == 3) {
                auto p = row + x*3;
                color = 0xff000000u | (std::uint32_t(input[p]) << 16) | (std::uint32_t(input[p+1]) << 8) | input[p+2];
            } else if (mode == 2) color = rgb555(u16(input, row + x*2), preserve_ps1_alpha);
            else {
                unsigned index = mode == 0 ? (input[row + x/2] >> ((x & 1)*4)) & 15 : input[row+x];
                color = rgb555(colors[static_cast<std::size_t>(palette_base) + index], preserve_ps1_alpha);
            }
            out.pixels[std::size_t(y) * width + x] = color;
        }
    }
    return out;
}
Archive::Archive(Bytes bytes) : bytes_(std::move(bytes)) {
    require(bytes_.size() >= 16 && std::memcmp(bytes_.data(), "@(#)GT-ARC", 10) == 0, "Invalid GT-ARC");
    compressed_ = (u16(bytes_, 12) & 0x8000) != 0;
    auto count = u16(bytes_, 14);
    require(std::size_t(count) * 12 <= bytes_.size() - 16, "Truncated GT-ARC directory");
    for (unsigned i = 0; i < count; ++i) {
        std::size_t p = 16 + i*12;
        ArchiveEntry e{u32(bytes_, p), u32(bytes_, p+4), u32(bytes_, p+8)};
        auto stored = compressed_ ? e.stored_size : e.size;
        require(e.offset <= bytes_.size() && stored <= bytes_.size() - e.offset, "GT-ARC entry outside file");
        require(e.size <= max_asset, "GT-ARC output too large");
        entries_.push_back(e);
    }
}
Bytes Archive::extract(std::size_t index) const {
    if (index >= entries_.size()) throw std::out_of_range("GT-ARC entry index");
    const auto& e = entries_[index];
    auto input = std::span<const std::uint8_t>(bytes_).subspan(e.offset, compressed_ ? e.stored_size : e.size);
    return compressed_ ? decompress_lz(input, e.size) : Bytes(input.begin(), input.end());
}
}
