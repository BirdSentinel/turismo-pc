#include "gpu.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
namespace {
void check(bool ok, const char* message) { if (!ok) throw std::runtime_error(message); }
void send(PrimitiveRenderer& renderer, std::initializer_list<std::uint32_t> packet) {
    renderer.submit({packet.begin(), packet.size()});
}
}
int main(int argc, char** argv) {
    try {
        check(argc == 2, "Need assets path");
        {
        PrimitiveRenderer renderer;
        // A draw environment and its geometry can share one packet span.
        // In particular, rear mirrors set area and offset together.
        send(renderer, {0xe3000000u | 2 | (2 << 10),
                        0xe4000000u | 4 | (4 << 10),
                        0xe5000000u | 1 | (1 << 11),
                        0x600000ff, 0, 0x00080008,
                        0, // NOP must not discard the following commands.
                        0xe1000020, 0x6a00ff00, 0x00020003,
                        0x40ff0000, 0x00010001, 0x00010003,
                        0x200000ff, 0x00020001, 0x00020003, 0x00040001,
                        0x6800ff00, 0x00030003});
        check(renderer.pixel(1,2)==0 && renderer.pixel(5,2)==0 &&
              renderer.pixel(2,1)==0 && renderer.pixel(2,5)==0,
              "Chained drawing area/offset escaped viewport");
        check(renderer.pixel(4,3)==0x3ff && renderer.pixel(2,2)==0x7c00 &&
              renderer.pixel(2,3)==31 && renderer.pixel(4,4)==0x3e0,
              "Chained state, rectangle, NOP, line and polygon order");
        bool chain_threw=false;
        try { send(renderer,{0xe5000000,0x600000ff,0}); }
        catch(const std::runtime_error&) { chain_threw=true; }
        check(chain_threw,"Truncated command after draw state accepted");
        chain_threw=false;
        try { send(renderer,{0,0xff000000}); }
        catch(const std::runtime_error&) { chain_threw=true; }
        check(chain_threw,"Unsupported command after NOP accepted");
        }
        PrimitiveRenderer renderer;
        send(renderer, {0x600000ff, 0, 0x00040004});
        check(renderer.pixel(0,0) == 31 && renderer.pixel(3,3) == 31 && renderer.pixel(4,3) == 0, "Rectangle edges");
        send(renderer, {0xe3000000 | 2 | (2 << 10)});
        send(renderer, {0x6000ff00, 0, 0x00040004});
        check(renderer.pixel(1,1) == 31 && renderer.pixel(2,2) == 0x3e0, "Drawing area clipping");
        send(renderer, {0xe3000000});
        send(renderer, {0xe6000001});
        send(renderer, {0x680000ff, 0x000a000a});
        send(renderer, {0xe6000002});
        send(renderer, {0x6800ff00, 0x000a000a});
        check(renderer.pixel(10,10) == 0x801f, "Mask-bit protection");
        send(renderer, {0xe6000000});
        send(renderer, {0xe1000020}); // additive semitransparency
        send(renderer, {0x6a00ff00, 0});
        check(renderer.pixel(0,0) == 0x3ff, "Additive blending");
        send(renderer, {0xe5000000 | 20 | (20 << 11)});
        send(renderer, {0x68ff0000, 0});
        check(renderer.pixel(20,20) == 0x7c00, "Drawing offset");
        send(renderer, {0xe5000000});
        // Verify byte packing independently of the readback implementation,
        // including a partial final word and horizontal VRAM wrap.
        renderer.upload(105,500,1,1,std::array<std::uint16_t,1>{0xabcd});
        Image rgb24{3,1,{0xff112233,0xff445566,0xff778899}};
        renderer.upload_rgb24(101,500,rgb24);
        check(renderer.pixel(101,500) == 0x2211 && renderer.pixel(102,500) == 0x4433 &&
              renderer.pixel(103,500) == 0x6655 && renderer.pixel(104,500) == 0x8877 &&
              renderer.pixel(105,500) == 0xab99, "RGB24 byte packing/preserved neighbor");
        check(renderer.read_display24(101,500,3,1).pixels == rgb24.pixels, "RGB24 readback");
        Image wrap24{2,1,{0xff112233,0xff445566}};
        renderer.upload_rgb24(1023,500,wrap24);
        check(renderer.pixel(1023,500) == 0x2211 && renderer.pixel(0,500) == 0x4433 && renderer.pixel(1,500) == 0x6655, "RGB24 VRAM wrap");
        // Two triangles sharing a diagonal must cover a quad once, not leave
        // cracks or add the shared edge twice under semi-transparency.
        send(renderer, {0x60000000, 0x001e001e, 0x000a000a});
        send(renderer, {0x2a000040, 0x001e001e, 0x001e0028, 0x0028001e, 0x00280028});
        for (int y = 30; y < 40; ++y) for (int x = 30; x < 40; ++x)
            check(renderer.pixel(x,y) == 8, "Quad diagonal ownership");
        renderer.reset();
        send(renderer,{0x400000ff,10u|(10u<<16),14u|(12u<<16)});
        check(renderer.pixel(10,10)==31 && renderer.pixel(12,11)==31 && renderer.pixel(14,12)==31,
              "Flat line endpoints and slope");
        send(renderer,{0xe3000000u|20u|(20u<<10)});
        send(renderer,{0xe4000000u|22u|(22u<<10)});
        send(renderer,{0x4000ff00,21u|(24u<<16),21u|(18u<<16)});
        check(renderer.pixel(21,19)==0 && renderer.pixel(21,20)==992 && renderer.pixel(21,22)==992 && renderer.pixel(21,23)==0,
              "Descending line clipping");
        send(renderer,{0x400000ff,20u|(21u<<16),20u|(21u<<16)});
        check(renderer.pixel(20,21)==31,"Zero-length line");
        renderer.reset();
        auto tim = unpack_gtzip(read_file(std::filesystem::path(argv[1]) / "boot_splash_main.bin"));
        auto expected = decode_tim(tim);
        renderer.upload_tim(tim, 0x01ff0340, 832);
        // Same six texture pages and tile extents used by the original BOOT.
        for (int row = 0; row < 2; ++row) for (int col = 0; col < 3; ++col) {
            send(renderer, {0xe1000000u | unsigned(13 + col + row*16)});
            send(renderer, {0x65808080, unsigned(col*256) | (unsigned(row*256) << 16), 0x7ff40000,
                            unsigned(col == 2 ? 128 : 256) | (unsigned(row ? 224 : 256) << 16)});
        }
        check(renderer.read_display(0,0,640,480).pixels == expected.pixels, "Tiled original TIM rendering");
        bool threw = false;
        try { send(renderer, {0x64808080}); } catch (const std::runtime_error&) { threw = true; }
        check(threw, "Truncated primitive accepted");
        std::cout << "PASS: native primitive clipping, mask, blend, offset, quad ownership, RGB24 packing and original tiled texture.\n";
        return 0;
    } catch (const std::exception& e) { std::cerr << "FAIL: " << e.what() << '\n'; return 1; }
}
