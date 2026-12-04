#include "formats.hpp"
#include <iostream>
#include <stdexcept>
#include <string>
#include <cstring>
extern "C" int wrap_angle(int);
extern "C" int angle_delta(int, int);
using namespace turismo;
namespace {
void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
template<class F> void rejects(F test) {
    bool threw = false;
    try { test(); } catch (const std::exception&) { threw = true; }
    check(threw, "Malformed data was accepted");
}
void put16(Bytes& data, std::size_t offset, std::uint16_t value) {
    data.at(offset) = value & 255;
    data.at(offset+1) = value >> 8;
}
void put32(Bytes& data, std::size_t offset, std::uint32_t value) {
    put16(data, offset, value & 65535);
    put16(data, offset+2, value >> 16);
}
}
int main(int argc, char** argv) {
    try {
        check(argc == 3, "Need assets and data paths");
        check(decompress_lz(Bytes{0, 'a', 'b', 'c'}, 3) == Bytes({'a','b','c'}), "Literal decode");
        check(decompress_lz(Bytes{2, 'a', 3, 0}, 7) == Bytes(7, 'a'), "Overlapping reference");
        check(decompress_lz(Bytes{8, 'a', 'b', 'c', 0, 0x80, 2}, 6) == Bytes({'a','b','c','a','b','c'}), "Long distance encoding");
        rejects([] { decompress_lz(Bytes{1, 0, 0}, 3); });
        rejects([] { decompress_lz(Bytes{0}, 1); });
        rejects([] { decompress_lz(Bytes{2, 'a', 3, 0}, 4); });
        rejects([] { unpack_gtzip(Bytes(16)); });
        rejects([] { decode_tim(Bytes(8)); });
        // A 2-pixel direct-color TIM exercises RGB555 expansion and input bounds.
        Bytes tim(24);
        put32(tim, 0, 16); put32(tim, 4, 2); put32(tim, 8, 16);
        put16(tim, 16, 2); put16(tim, 18, 1);
        put16(tim, 20, 31); put16(tim, 22, 31 << 10);
        auto image = decode_tim(tim);
        check(image.width == 2 && image.height == 1, "TIM dimensions");
        check(image.pixels == std::vector<std::uint32_t>({0xffff0000, 0xff0000ff}), "TIM RGB555 colors");
        tim.pop_back();
        rejects([&] { decode_tim(tim); });
        Bytes arc(31);
        std::memcpy(arc.data(), "@(#)GT-ARC", 10);
        put16(arc, 14, 1); put32(arc, 16, 28); put32(arc, 20, 3); put32(arc, 24, 3);
        arc[28] = 'a'; arc[29] = 'b'; arc[30] = 'c';
        check(Archive(arc).extract(0) == Bytes({'a','b','c'}), "Raw archive extraction");
        rejects([&] { Archive(arc).extract(1); });
        put32(arc, 16, 32);
        rejects([&] { Archive invalid(arc); });
        for (int angle = -20000; angle < 20000; ++angle) {
            int wrapped = wrap_angle(angle);
            check(wrapped >= -2048 && wrapped < 2048, "Original angle range");
            check((angle - wrapped) % 4096 == 0, "Original angle equivalence");
        }
        check(angle_delta(-2048, 2047) == 1, "Original angle seam");
        const std::filesystem::path assets(argv[1]), data(argv[2]);
        auto splash = decode_tim(unpack_gtzip(read_file(assets / "boot_splash_main.bin")));
        check(splash.width == 640 && splash.height == 480, "Original splash dimensions");
        auto sub = decode_tim(unpack_gtzip(read_file(assets / "boot_splash_sub_us.bin")));
        check(sub.width == 640 && sub.height == 480, "Original secondary splash dimensions");
        std::size_t members = 0, bytes = 0;
        for (auto file : {"ARCADE.DAT", "ARCADE2.DAT", "CAR.DAT", "CARCADE.DAT", "COURSE.DAT"}) {
            Archive archive(read_file(data / file));
            for (std::size_t i = 0; i < archive.entries().size(); ++i) {
                auto decoded = archive.extract(i);
                check(decoded.size() == archive.entries()[i].size, "Decoded archive member length");
                ++members; bytes += decoded.size();
            }
            std::cout << file << ": " << archive.entries().size() << " members validated\n";
        }
        Archive menu(read_file(data / "MENU_IMG.ARC"));
        for (std::size_t language = 0; language < menu.entries().size(); ++language) {
            Archive inner(menu.extract(language));
            for (std::size_t i = 0; i < inner.entries().size(); ++i) {
                bytes += inner.extract(i).size(); ++members;
            }
        }
        std::cout << "Passed: malformed inputs, LZ, TIM, raw/nested archives, original angle routines.\n"
                  << members << " real archive members, " << bytes << " decoded bytes.\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "FAIL: " << e.what() << '\n';
        return 1;
    }
}
