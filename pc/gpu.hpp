#pragma once
#include "formats.hpp"
#include <array>
#include <span>

namespace turismo {
// Sub-pixel screen position (before the drawing offset), reciprocal depth
// and texel coordinates of one triangle vertex in the precise geometry mode.
struct PreciseVertex {double x{},y{},inv_z{},u{},v{};};
// Native software primitive renderer. Receives draw packets from the ported
// game; does not execute CPU instructions or emulate GPU registers/timing/DMA.
class PrimitiveRenderer {
public:
    PrimitiveRenderer();
    void reset();
    void upload(int x, int y, int width, int height, std::span<const std::uint16_t> pixels);
    void upload_tim(std::span<const std::uint8_t> tim, int clut_xy = -1, int image_xy = -1);
    // Execute all commands in order; reject truncated or unsupported commands.
    void submit(std::span<const std::uint32_t> words);
    // A single three-vertex polygon packet plus its precise vertices. The
    // packet's integer vertices still decide validity (size limit), color,
    // texture page and CLUT; positions/UVs come from the precise data.
    void submit(std::span<const std::uint32_t> words, std::span<const PreciseVertex> precise);
    Image read_display(int x, int y, int width, int height) const;
    void upload_rgb24(int word_x, int y, const Image& image);
    Image read_display24(int word_x, int y, int width, int height) const;
    std::uint16_t pixel(int x, int y) const;
private:
    struct Vertex { int x{}, y{}, u{}, v{}, r{}, g{}, b{}; };
    std::vector<std::uint16_t> pixels_;
    unsigned page_{}, window_{};
    int clip_left_{}, clip_top_{}, clip_right_{1023}, clip_bottom_{511};
    int offset_x_{}, offset_y_{};
    bool force_mask_{}, check_mask_{};
    std::uint16_t sample(int u, int v, unsigned clut) const;
    void put(int x, int y, std::uint16_t color, bool blend);
    void triangle(Vertex a, Vertex b, Vertex c, unsigned clut, bool textured, bool raw, bool blend, bool dither);
    void triangle_precise(const Vertex* v, const PreciseVertex* p, unsigned clut, bool textured, bool raw, bool blend, bool dither);
    void shade(int x, int y, int u, int v, int r, int g, int b, unsigned clut, bool textured, bool raw, bool blend, bool dither);
};
}
