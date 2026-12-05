// Draws the same random primitive streams with the software rasterizer and
// with the Vulkan backend (VRAM mode, precise vertices, output targets with
// every anchor) and compares the pixels. Integer paths must match exactly;
// output-target triangles interpolate in 32-bit floats on the GPU instead of
// doubles, so a tiny share of texel/colour rounding ties may differ.
// Needs a Vulkan device; exits 77 (skipped) without one.
#include "gpu.hpp"
#include "vulkan_renderer.hpp"
#include <SDL3/SDL.h>
#include <cstdio>
#include <cstdlib>
#include <random>

using namespace turismo;
namespace {
struct Pair {
    PrimitiveRenderer cpu, gpu;
    std::vector<std::uint32_t> last;
    std::uint32_t e[8]{};
    void submit(std::span<const std::uint32_t> words) { for (auto w : words) if ((w >> 29) == 7) e[(w >> 24) & 7] = w; last.assign(words.begin(), words.end()); cpu.submit(words); with_gpu([&] { gpu.submit(words); }); }
    void submit(std::span<const std::uint32_t> words, std::span<const PreciseVertex> precise) { cpu.submit(words, precise); with_gpu([&] { gpu.submit(words, precise); }); }
    void upload(int x, int y, int w, int h, std::span<const std::uint16_t> data) { cpu.upload(x, y, w, h, data); with_gpu([&] { gpu.upload(x, y, w, h, data); }); }
    template <class F> void with_gpu(F f) { set_gpu_raster_enabled(true); f(); set_gpu_raster_enabled(false); }
    template <class F> void both(F f) { f(cpu); with_gpu([&] { f(gpu); }); }
};
std::mt19937 rng(1234);
int rnd(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); }
unsigned xy(int x, int y) { return (unsigned(x) & 0xffff) | (unsigned(y) << 16); }
// split: VRAM mode drawing alternately into the top and bottom halves while
// sampling textures and CLUTs from the other half, so later primitives read
// what earlier ones drew (batch splitting) but no primitive reads its own
// output, which the hardware leaves undefined.
void random_primitives(Pair& p, int count, int width, int height, bool precise, bool masks, bool split = false) {
    unsigned page = 0;
    for (int n = 0; n < count; ++n) {
        if (rnd(0, 9) == 0) {
            page = unsigned(rnd(0, 0x3fff) & ~0x180u) | (unsigned(rnd(0, 2)) << 7);
            const std::uint32_t state[] = {0xe1000000u | page,
                                           0xe2000000u | (rnd(0, 3) == 0 ? unsigned(rnd(0, 0xfffff)) : 0u),
                                           0xe6000000u | (masks ? unsigned(rnd(0, 3)) : 0u)};
            p.submit(state);
        }
        int base = 0;
        unsigned other = 0;   // texture page bit 4 / CLUT rows of the other half
        if (split) {
            const int half = rnd(0, 1);
            base = half ? 256 : 0;
            other = half ? 0u : 16u;
            page = (page & ~16u) | other;
            const std::uint32_t state[] = {0xe1000000u | page, 0xe3000000u | (unsigned(base) << 10),
                                           0xe4000000u | unsigned(width - 1) | (unsigned(base + height - 1) << 10)};
            p.submit(state);
        }
        auto clut_row = [&] { return unsigned(split ? (other ? rnd(256, 511) : rnd(0, 255)) : rnd(0, 511)); };
        const int kind = rnd(0, 9);
        const unsigned color = unsigned(rnd(0, 0xffffff));
        if (kind < 6) {
            unsigned op = 0x20u | unsigned(rnd(0, 31) & ~8);
            const bool quad = rnd(0, 2) == 0;
            if (quad) op |= 8;
            const bool textured = op & 4, gouraud = op & 16;
            const int vertices = quad ? 4 : 3;
            const int cx = rnd(-50, width + 50), cy = rnd(-50, height + 50) + base, size = rnd(0, 3) == 0 ? 400 : 60;
            std::vector<std::uint32_t> words{(op << 24) | color};
            std::vector<PreciseVertex> pv;
            for (int i = 0; i < vertices; ++i) {
                if (i && gouraud) words.push_back(unsigned(rnd(0, 0xffffff)));
                const int x = cx + rnd(-size, size), y = cy + rnd(-size, size);
                words.push_back(xy(x, y));
                const int u = rnd(0, 255), v = rnd(0, 255);
                if (textured) {
                    unsigned high = 0;
                    if (i == 0) high = unsigned(rnd(0, 63)) | (clut_row() << 6);
                    if (i == 1) high = (split ? (unsigned(rnd(0, 15)) | other) : unsigned(rnd(0, 31))) | (unsigned(rnd(0, 3)) << 5) | (unsigned(rnd(0, 2)) << 7);
                    words.push_back(unsigned(u) | (unsigned(v) << 8) | (high << 16));
                }
                pv.push_back({x + rnd(-8, 8) / 16.0, y + rnd(-8, 8) / 16.0, 1.0 / rnd(100, 4000), u + rnd(-4, 4) / 8.0, v + rnd(-4, 4) / 8.0});
            }
            if (precise && !quad) p.submit(words, pv); else p.submit(words);
        } else if (kind < 9) {
            unsigned op = 0x60u | unsigned(rnd(0, 31));
            const bool textured = op & 4;
            std::vector<std::uint32_t> words{(op << 24) | color, xy(rnd(-20, width), rnd(-20, height) + base)};
            if (textured) words.push_back(unsigned(rnd(0, 0xffff)) | (unsigned(rnd(0, 63)) << 16) | (clut_row() << 22));
            if (((op >> 3) & 3) == 0) words.push_back(unsigned(rnd(0, 200)) | (unsigned(rnd(0, 120)) << 16));
            p.submit(words);
        } else {
            const unsigned op = rnd(0, 1) ? 0x40u : 0x42u;
            const std::uint32_t words[] = {(op << 24) | color, xy(rnd(-20, width + 20), rnd(-20, height + 20) + base), xy(rnd(-20, width + 20), rnd(-20, height + 20) + base)};
            p.submit(words);
        }
    }
}
int compare(const char* name, const std::vector<std::uint16_t>& a, const std::vector<std::uint16_t>& b, double allowed) {
    std::size_t diff = 0;
    for (std::size_t i = 0; i < a.size(); ++i) diff += a[i] != b[i];
    const double share = a.empty() ? 0 : double(diff) / a.size();
    std::printf("%-28s %9zu pixels, %7zu differ (%.4f%%)\n", name, a.size(), diff, share * 100);
    return share <= allowed ? 0 : 1;
}
std::vector<std::uint16_t> vram(const PrimitiveRenderer& r) {
    std::vector<std::uint16_t> out(1024 * 512);
    for (int y = 0; y < 512; ++y) for (int x = 0; x < 1024; ++x) out[std::size_t(y) * 1024 + x] = r.pixel(x, y);
    return out;
}
std::vector<std::uint16_t> target(PrimitiveRenderer& r) {
    auto image = r.read_target();
    std::vector<std::uint16_t> out(image.pixels.size());
    for (std::size_t i = 0; i < out.size(); ++i) {
        const auto c = image.pixels[i];
        out[i] = std::uint16_t(((c >> 19) & 31) | (((c >> 11) & 31) << 5) | (((c >> 3) & 31) << 10));
    }
    return out;
}
void fill_vram(Pair& p) {
    std::vector<std::uint16_t> data(1024 * 512);
    for (auto& v : data) v = rnd(0, 7) == 0 ? 0 : std::uint16_t(rnd(0, 0xffff));
    p.upload(0, 0, 1024, 512, data);
}
}
int main() {
    if (!SDL_Init(SDL_INIT_VIDEO)) { std::printf("SDL: %s\n", SDL_GetError()); return 77; }
    SDL_Window* window = SDL_CreateWindow("vulkan parity", 64, 64, SDL_WINDOW_HIDDEN | SDL_WINDOW_VULKAN);
    std::unique_ptr<VulkanRenderer> vulkan;
    try { vulkan = std::make_unique<VulkanRenderer>(window); }
    catch (const std::exception& e) { std::printf("skipped: %s\n", e.what()); return 77; }
    std::printf("device: %s\n", vulkan->device_name().c_str());
    set_gpu_backend(vulkan.get());
    set_gpu_raster_enabled(false);
    int failures = 0;
    {   // Basic single primitives on a blank VRAM.
        auto first = [](const std::vector<std::uint16_t>& a, const std::vector<std::uint16_t>& b) {
            std::size_t x0 = 9999, y0 = 9999, x1 = 0, y1 = 0;
            for (std::size_t i = 0; i < a.size(); ++i) if (a[i] != b[i]) { x0 = std::min(x0, i % 1024); x1 = std::max(x1, i % 1024); y0 = std::min(y0, i / 1024); y1 = std::max(y1, i / 1024); }
            if (x1) std::printf("  diff bounds %zu,%zu - %zu,%zu\n", x0, y0, x1, y1);
        };
        const std::uint32_t rect[] = {0x60ff8040u, xy(10, 10), xy(50, 20)};
        const std::uint32_t tri[] = {0x20ff8040u, xy(100, 10), xy(150, 60), xy(90, 80)};
        const std::uint32_t gtri[] = {0x30ff0000u, xy(200, 10), 0x0000ff00u, xy(250, 60), 0x000000ffu, xy(190, 80)};
        const std::uint32_t line[] = {0x40ffffffu, xy(10, 100), xy(200, 150)};
        const std::uint32_t area[] = {0xe3000000u, 0xe4000000u | 639u | (479u << 10), 0xe5000000u};
        for (auto prim : {std::span<const std::uint32_t>(rect), std::span<const std::uint32_t>(tri), std::span<const std::uint32_t>(gtri), std::span<const std::uint32_t>(line)}) {
            Pair p; p.submit(area); p.submit(prim);
            auto a = vram(p.cpu), b = vram(p.gpu);
            failures += compare("basic", a, b, 0.0); first(a, b);
        }
        Pair p; fill_vram(p);
        { auto a = vram(p.cpu), b = vram(p.gpu); compare("after fill", a, b, 0.0); first(a, b); }
        {   // the GPU copy itself, not the CPU mirror
            std::vector<std::uint16_t> raw(1024 * 512);
            p.gpu.gpu_surface_backend()->read(p.gpu.gpu_vram_surface(), 0, 0, 1024, 512, raw.data());
            auto a = vram(p.cpu); failures += compare("after fill (gpu copy)", a, raw, 0.0); first(a, raw);
        }
        p.submit(area);
        const std::uint32_t ttri[] = {0x24808080u, xy(100, 10), 0x00000000u | (0x7f00u << 16), xy(150, 60), 0x2020u | (0x0105u << 16), xy(90, 80), 0x4040u};
        p.submit(ttri);
        { auto a = vram(p.cpu), b = vram(p.gpu); compare("textured tri", a, b, 0.0); first(a, b); }
        const std::uint32_t trect[] = {0x64808080u, xy(300, 10), 0x1020u | (0x7f00u << 16), xy(40, 30)};
        p.submit(trect);
        { auto a = vram(p.cpu), b = vram(p.gpu); compare("textured rect", a, b, 0.0); first(a, b); }
        for (int i = 0; i < 200; ++i) {
            random_primitives(p, 1, 640, 240, false, false, true);
            auto a = vram(p.cpu), b = vram(p.gpu);
            if (a != b) {
                std::printf("primitive %d differs:", i); for (auto w : p.last) std::printf(" %08x", w); std::printf(" state"); for (int k = 1; k < 7; ++k) std::printf(" %08x", p.e[k]); { int shown = 0; for (std::size_t k = 0; k < a.size() && shown < 6; ++k) if (a[k] != b[k]) { std::printf("\n  %zu,%zu cpu %04x gpu %04x", k % 1024, k / 1024, a[k], b[k]); ++shown; } } std::printf("\n");
                compare("one random", a, b, 0.0); first(a, b); break;
            }
        }
    }
    {   // VRAM mode, integer vertices, masks: exact.
        Pair p; fill_vram(p);
        const std::uint32_t area[] = {0xe3000000u, 0xe4000000u | 639u | (479u << 10), 0xe5000000u};
        p.submit(area);
        for (int i = 0; i < 4000; ++i) {
            random_primitives(p, 1, 640, 240, false, true, true);
            if (std::getenv("BISECT")) {
                auto a = vram(p.cpu), b = vram(p.gpu);
                if (a != b) {
                    std::printf("vram primitive %d differs:", i); for (auto w : p.last) std::printf(" %08x", w);
                    std::printf(" state"); for (int k = 1; k < 7; ++k) std::printf(" %08x", p.e[k]);
                    int shown = 0; for (std::size_t k = 0; k < a.size() && shown < 6; ++k) if (a[k] != b[k]) { std::printf("\n  %zu,%zu cpu %04x gpu %04x", k % 1024, k / 1024, a[k], b[k]); ++shown; }
                    std::printf("\n"); break;
                }
            }
        }
        failures += compare("vram integer", vram(p.cpu), vram(p.gpu), 0.0);
    }
    {   // VRAM mode, precise vertices (float planes on the GPU).
        Pair p; fill_vram(p);
        const std::uint32_t area[] = {0xe3000000u, 0xe4000000u | 639u | (479u << 10), 0xe5000000u | 8u | (8u << 11)};
        p.submit(area);
        random_primitives(p, 4000, 640, 240, true, false, true);
        failures += compare("vram precise", vram(p.cpu), vram(p.gpu), 0.002);
    }
    for (auto [w, h, lw, lh] : {std::array<int,4>{320, 240, 320, 240}, {1920, 1080, 427, 240}, {1080, 1920, 320, 569}, {1280, 960, 320, 240}}) {
        for (bool precise : {false, true}) {
            Pair p; fill_vram(p);
            p.both([&](PrimitiveRenderer& r) { r.set_output_target(w, h, lw, lh); });
            const std::uint32_t area[] = {0xe3000000u, 0xe4000000u | unsigned(lw - 1) | (unsigned(lh - 1) << 10), 0xe5000000u};
            p.submit(area);
            random_primitives(p, 1500, lw, lh, precise, true);
            for (auto anchor : {ScreenAnchor::Center, ScreenAnchor::Right, ScreenAnchor::Stretch}) {
                p.both([&](PrimitiveRenderer& r) { r.set_anchor(anchor); r.set_vertical_anchor(VerticalAnchor::Bottom); });
                random_primitives(p, 300, 320, 240, false, false);
            }
            char name[64];
            std::snprintf(name, sizeof name, "target %dx%d %s", w, h, precise ? "precise" : "integer");
            std::vector<std::uint16_t> a = target(p.cpu), b;
            p.with_gpu([&] { b = target(p.gpu); });
            failures += compare(name, a, b, 0.002);
        }
    }
    set_gpu_backend(nullptr);
    vulkan.reset();
    SDL_DestroyWindow(window);
    SDL_Quit();
    std::printf(failures ? "FAILED\n" : "passed\n");
    return failures ? 1 : 0;
}
