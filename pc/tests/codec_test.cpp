#include "mdec.hpp"
#include <algorithm>
#include <bit>
#include <cstring>
#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace turismo;
extern "C" {
unsigned int k_gtos_mdec_vlc_biased_base[768];
void mdec_vlc_decode(unsigned short*, unsigned short*);
int native_vlc_clz(unsigned int value) { return std::countl_zero(value); }
}
namespace {
const std::uint8_t* input_end;
void check(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
void ppm(const std::filesystem::path& path, const Image& image) {
    std::ofstream out(path, std::ios::binary);
    out << "P6\n" << image.width << ' ' << image.height << "\n255\n";
    for (auto color : image.pixels) {
        const char rgb[] = {char(color >> 16), char(color >> 8), char(color)};
        out.write(rgb, 3);
    }
}
}
extern "C" void* lz77_decompress(void* dst, void* src, int size) {
    auto start = static_cast<std::uint8_t*>(src);
    auto decoded = decompress_lz({start, static_cast<std::size_t>(input_end-start)}, size);
    std::memcpy(dst, decoded.data(), decoded.size());
    return dst;
}
int main(int argc, char** argv) {
    try {
        check(argc >= 3, "Need assets and data paths");
        auto table = read_file(std::filesystem::path(argv[1]) / "gtos_mdec_vlc.bin");
        check(table.size() == sizeof(k_gtos_mdec_vlc_biased_base), "VLC table size");
        std::memcpy(k_gtos_mdec_vlc_biased_base, table.data(), table.size());
        GtRunLevels neutral{16,16};
        for (int i = 0; i < 6; ++i) { neutral.codes.push_back(1 << 10); neutral.codes.push_back(0xfe00); }
        auto gray = decode_run_levels(neutral);
        check(std::all_of(gray.pixels.begin(), gray.pixels.end(), [](auto color) { return color == 0xff808080; }), "Zero DC must decode to neutral gray");
        for (int i = 2; i < 6; ++i) neutral.codes[i*2] = (1 << 10) | 512;
        auto black = decode_run_levels(neutral);
        check(std::all_of(black.pixels.begin(), black.pixels.end(), [](auto color) { return color == 0xff000000; }), "Minimum luma DC must decode to black");
        bool rejected = false;
        try { decode_gt_vlc(Bytes(10), table); } catch (const std::runtime_error&) { rejected = true; }
        check(rejected, "Invalid GT image accepted");
        Archive title(read_file(std::filesystem::path(argv[2]) / "TITLE.DAT"));
        std::vector<Image> images;
        for (std::size_t i = 0; i < title.entries().size(); ++i) {
            auto input = title.extract(i);
            auto native = decode_gt_vlc(input, table);
            // The original implementation prefetches up to two halfwords;
            // zero padding gives those reads valid backing memory in this test.
            auto padded = input;
            padded.resize(input.size() + 16);
            input_end = padded.data() + input.size();
            std::vector<unsigned short> reference(native.codes.size()+2+64, 0xffff);
            mdec_vlc_decode(reinterpret_cast<unsigned short*>(padded.data()), reference.data());
            check(std::equal(native.codes.begin(), native.codes.end(), reference.begin()+2), "Native VLC differs from original game C");
            images.push_back(decode_run_levels(native));
        }
        check(images.size() == 40, "US title image count");
        if (argc > 3) {
            std::filesystem::path output(argv[3]);
            std::filesystem::create_directories(output);
            Image title_image{640,480,std::vector<std::uint32_t>(640*480)};
            for (int tile = 0; tile < 12; ++tile) {
                const auto& image = images[tile];
                check(image.width == 160 && image.height == 160, "Title tile dimensions");
                for (int y = 0; y < 160; ++y) for (int x = 0; x < 160; ++x)
                    title_image.pixels[(tile/4*160+y)*640 + tile%4*160+x] = image.pixels[y*160+x];
            }
            ppm(output / "title.ppm", title_image);
            for (int i : {12,15,18,23,28,30,35,39}) ppm(output / ("item-"+std::to_string(i)+".ppm"),images[i]);
        }
        std::cout << "PASS: all 40 TITLE.DAT images; native VLC exactly matches original C; native IDCT/color conversion, gray/black cases and bounds checked.\n";
        return 0;
    } catch (const std::exception& e) { std::cerr << "FAIL: " << e.what() << '\n'; return 1; }
}
