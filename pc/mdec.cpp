#include "mdec.hpp"
#include <algorithm>
#include <bit>
#include <stdexcept>

namespace turismo {
namespace {
std::uint16_t u16(std::span<const std::uint8_t> data, std::size_t offset) {
    if (offset > data.size() || data.size() - offset < 2) throw std::runtime_error("Truncated GT image");
    return data[offset] | (std::uint16_t(data[offset+1]) << 8);
}
std::uint32_t u32(std::span<const std::uint8_t> data, std::size_t offset) {
    return u16(data,offset) | (std::uint32_t(u16(data,offset+2)) << 16);
}
class Bits {
public:
    explicit Bits(std::span<const std::uint8_t> input) : input_(input) {}
    std::uint32_t peek() const {
        std::uint32_t result = 0;
        for (unsigned i = 0; i < 32; ++i) {
            auto bit = pos_ + i;
            auto word_byte = (bit / 16) * 2;
            result <<= 1;
            if (word_byte + 1 < input_.size()) result |= (u16(input_, word_byte) >> (15 - bit % 16)) & 1;
        }
        return result;
    }
    void consume(unsigned count) {
        if (count == 0 || count > 32 || pos_ + count > (input_.size() / 2) * 16)
            throw std::runtime_error("Invalid/truncated GT VLC code");
        pos_ += count;
    }
private:
    std::span<const std::uint8_t> input_;
    std::size_t pos_ = 0;
};
// Quantization and IDCT constants loaded by the original libpress.c.
constexpr std::array<int,64> quant = {
    2,16,16,19,16,19,22,22,22,22,22,22,26,24,26,27,
    27,27,26,26,26,26,27,27,27,29,29,29,34,34,34,29,
    29,29,27,27,29,29,32,32,34,34,37,38,37,35,35,34,
    35,38,38,40,40,40,48,48,46,46,56,56,58,69,69,83
};
constexpr std::array<int,64> scale = {
    23170,23170,23170,23170,23170,23170,23170,23170,
    32138,27245,18204,6392,-6393,-18205,-27246,-32139,
    30273,12539,-12540,-30274,-30274,-12540,12539,30273,
    27245,-6393,-32139,-18205,18204,32138,6392,-27246,
    23170,-23171,-23171,23170,23170,-23171,-23171,23170,
    18204,-32139,6392,27245,-27246,-6393,32138,-18205,
    12539,-30274,30273,-12540,-12540,30273,-30274,12539,
    6392,-18205,27245,-32139,32138,-27246,18204,-6393
};
constexpr std::array<int,64> zigzag = {
    0,1,8,16,9,2,3,10,17,24,32,25,18,11,4,5,
    12,19,26,33,40,48,41,34,27,20,13,6,7,14,21,28,
    35,42,49,56,57,50,43,36,29,22,15,23,30,37,44,51,
    58,59,52,45,38,31,39,46,53,60,61,54,47,55,62,63
};
int signed10(unsigned value) { return int((value & 1023) ^ 512) - 512; }
using Block = std::array<int,64>;
void idct(Block& block) {
    Block temp;
    for (int pass = 0; pass < 2; ++pass) {
        for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) {
            std::int64_t sum = 0;
            for (int z = 0; z < 8; ++z) sum += std::int64_t(block[y + z*8]) * (scale[x + z*8] >> 3);
            temp[x + y*8] = static_cast<int>((sum + 4095) >> 13);
        }
        block = temp;
    }
    for (auto& sample : block) {
        sample = ((sample & 511) ^ 256) - 256;
        sample = std::clamp(sample, -128, 127);
    }
}
Block decode_block(std::span<const std::uint16_t> codes, std::size_t& pos) {
    auto next = [&]() { if (pos == codes.size()) throw std::runtime_error("Truncated run-level block"); return codes[pos++]; };
    Block block{};
    auto code = next();
    while (code == 0xfe00) code = next();
    int q = code >> 10;
    int index = 0;
    int value = signed10(code) * quant[0];
    for (;;) {
        if (q == 0) value = signed10(code) * 2;
        block[q ? zigzag[index] : index] = std::clamp(value, -1024, 1023);
        code = next();
        index += (code >> 10) + 1;
        if (index >= 64) break;
        value = (signed10(code) * quant[index] * q + 4) >> 3;
    }
    idct(block);
    return block;
}
}
GtRunLevels decode_gt_vlc(std::span<const std::uint8_t> input, std::span<const std::uint8_t> lookup) {
    if (lookup.size() != 3072) throw std::runtime_error("Invalid GT VLC lookup table size");
    auto words = u16(input,0);
    auto command = u16(input,2);
    int width = u16(input,4), height = u16(input,6);
    unsigned dc_size = u16(input,8);
    if ((command & 0xe000) != 0x2000 || width <= 0 || height <= 0 || width > 1024 || height > 512 || input.size() < 10 || dc_size > input.size()-10)
        throw std::runtime_error("Invalid GT image header");
    auto blocks = std::size_t((width + 15) / 16) * ((height + 15) / 16) * 6;
    if (words*2u < blocks*2 || words*2u > blocks*65+64) throw std::runtime_error("Invalid GT image run-level length");
    auto dc = decompress_lz(input.subspan(10, dc_size), blocks*2);
    Bits bits(input.subspan(10+dc_size));
    GtRunLevels output{width, height};
    output.codes.reserve(words*2);
    auto emit = [&](std::uint16_t code) {
        if (output.codes.size() == words*2u) throw std::runtime_error("GT VLC output overflow");
        output.codes.push_back(code);
    };
    for (std::size_t block = 0; block < blocks; ++block) {
        emit((std::uint16_t(dc[block]) << 8) | dc[blocks+block]);
        unsigned coefficients = 0;
        for (;;) {
            auto value = bits.peek();
            if (value & 0x80000000u) {
                if ((value >> 29) < 6) { emit(0xfe00); bits.consume(2); break; }
                emit((value >> 29) == 6 ? 1 : 0x3ff);
                bits.consume(3);
            } else {
                unsigned leading = std::countl_zero(value);
                if (leading < 1 || leading > 11) throw std::runtime_error("Invalid GT VLC prefix");
                unsigned group = leading;
                if (leading >= 9) { bits.consume(9); leading -= 9; value = bits.peek(); }
                if (group == 5) {
                    bits.consume(6); emit(static_cast<std::uint16_t>(bits.peek() >> 16)); bits.consume(16);
                } else {
                    auto offset = group*256 + ((value >> (23-leading)) & 0xfc);
                    auto entry = u32(lookup, offset);
                    auto length = entry >> 26;
                    if (length == 0 || length > 17) throw std::runtime_error("Invalid GT VLC lookup entry");
                    emit(static_cast<std::uint16_t>(entry)); bits.consume(length);
                }
            }
            if (++coefficients > 63) throw std::runtime_error("Too many GT AC coefficients");
        }
    }
    // The original pads its DMA transfer with FE00. Keeping the same length
    // enables exact comparison against its VLC C routine in codec tests.
    output.codes.resize(words*2, 0xfe00);
    return output;
}
Image decode_run_levels(const GtRunLevels& input) {
    if (input.width <= 0 || input.height <= 0 || input.width > 1024 || input.height > 512)
        throw std::runtime_error("Invalid run-level image dimensions");
    Image out{input.width, input.height, std::vector<std::uint32_t>(std::size_t(input.width)*input.height)};
    std::size_t pos = 0;
    // GT streams macroblocks down a 16-pixel column before advancing right.
    for (int mx = 0; mx < input.width; mx += 16) for (int my = 0; my < input.height; my += 16) {
        auto cr = decode_block(input.codes,pos), cb = decode_block(input.codes,pos);
        for (int quadrant = 0; quadrant < 4; ++quadrant) {
            auto y_block = decode_block(input.codes,pos);
            int xx = (quadrant & 1)*8, yy = (quadrant >> 1)*8;
            for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) {
                int px = mx+xx+x, py = my+yy+y;
                if (px >= input.width || py >= input.height) continue;
                int ci = (x+xx)/2 + ((y+yy)/2)*8;
                int luminance = y_block[x+y*8] + 128;
                int red = std::clamp(luminance + ((1436*cr[ci]) >> 10), 0, 255);
                int green = std::clamp(luminance + ((-352*cb[ci]-731*cr[ci]) >> 10), 0, 255);
                int blue = std::clamp(luminance + ((1815*cb[ci]) >> 10), 0, 255);
                out.pixels[std::size_t(py)*input.width+px] = 0xff000000u | (unsigned(red)<<16) | (unsigned(green)<<8) | unsigned(blue);
            }
        }
    }
    return out;
}
Image decode_gt_image(std::span<const std::uint8_t> input, std::span<const std::uint8_t> lookup) {
    return decode_run_levels(decode_gt_vlc(input, lookup));
}
}
