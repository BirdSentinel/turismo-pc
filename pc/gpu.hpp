#pragma once
#include "formats.hpp"
#include <array>
#include <span>

namespace turismo {
// Sub-pixel screen position (before the drawing offset), reciprocal depth
// and texel coordinates of one triangle vertex in the precise geometry mode.
struct PreciseVertex {double x{},y{},inv_z{},u{},v{};};
// Horizontal placement of 320-wide 2D layout inside a wider logical frame
// (PC output target only). Left also places wide 3D, which is laid out in
// the full logical width. Stretch scales x to the whole target width.
enum class ScreenAnchor {Left,Center,Right,Stretch};
// Vertical placement of 240-line 2D layout inside a taller logical frame.
// Top also places tall 3D, which is laid out in the full logical height.
enum class VerticalAnchor {Top,Middle,Bottom};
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
    // PC output target (not part of the original GPU). While set, every draw
    // command (polygon, rectangle, line) renders into a separate width x
    // height 15-bit image that shows a logical_width x 240 frame instead of
    // the VRAM display area. Uploads, texture/CLUT reads and pixel() keep
    // using VRAM. Draw offset and drawing area stay in logical coordinates
    // and follow the current anchor. Without a target nothing changes.
    void set_output_target(int width, int height, int logical_width, int logical_height = 240);
    void clear_output_target();
    bool has_output_target() const { return target_width_ > 0; }
    int logical_width() const { return target_width_ > 0 ? logical_width_ : 320; }
    int logical_height() const { return target_width_ > 0 ? logical_height_ : 240; }
    void set_anchor(ScreenAnchor anchor) { anchor_ = anchor; }
    ScreenAnchor anchor() const { return anchor_; }
    void set_vertical_anchor(VerticalAnchor anchor) { vertical_anchor_ = anchor; }
    VerticalAnchor vertical_anchor() const { return vertical_anchor_; }
    // Target draws are queued and rasterized in parallel row bands; this
    // (and read_target/put_display_pixels/uploads) completes them in order.
    void flush_target();
    Image read_target();
    // Same, into a caller-kept image whose pixel buffer is reused, so a
    // native-resolution frame does not allocate and fault in 8 MB each time.
    void read_target(Image& image);
    // Overwrites a logical display rectangle: a VRAM upload without a target,
    // a nearest-neighbour scaled copy into the target (current anchor) with one.
    void put_display_pixels(int x, int y, int width, int height, std::span<const std::uint16_t> pixels);
    // Copy of the VRAM and drawing state without the output target.
    PrimitiveRenderer without_target() const;
private:
    struct Vertex { int x{}, y{}, u{}, v{}, r{}, g{}, b{}; };
    std::vector<std::uint16_t> target_;
    int target_width_{}, target_height_{}, logical_width_{320}, logical_height_{240};
    double scale_x_{1}, scale_y_{1};
    ScreenAnchor anchor_{ScreenAnchor::Left};
    VerticalAnchor vertical_anchor_{VerticalAnchor::Top};
    double map_x(double logical) const;
    double unmap_x(double target) const;
    double unit_x() const;
    double map_y(double logical) const;
    // Hardware 511-line limit, raised by the extra rows of a taller target
    // frame so a polygon that spans it is judged like one spanning 240 lines.
    int polygon_height_limit() const { return has_output_target() ? 511 + logical_height_ - 240 : 511; }
    double unmap_y(double target) const;
    struct TargetBounds { int x0, y0, x1, y1; };
    TargetBounds target_clip() const;
public:
    // One queued target primitive with its GPU state and setup (internal).
    struct TargetCommand {
        enum class Kind : std::uint8_t { Triangle, Rectangle, Line } kind{};
        unsigned page{}, window{}, clut{};
        bool force_mask{}, check_mask{}, textured{}, raw{}, blend{}, dither{}, constant_color{}, perspective{};
        int x0{}, y0{}, x1{}, y1{};            // inclusive, clipped target bounds
        std::int64_t px[3]{}, py[3]{};         // triangle: fixed-point, counter-clockwise
        bool ab{}, bc{}, ca{};                 // top-left edge flags
        double sample_x{}, sample_y{};         // attribute sample offset in target pixels
        double plane[6][3]{};                  // r,g,b,u,v,w: dx, dy, base
        int r{}, g{}, b{}, umin{}, umax{}, vmin{}, vmax{};
        int u{}, v{}, width{}, height{};       // rectangle source
        double col_scale{}, col_offset{}, row_scale{}, row_offset{};
        double lx0{}, ly0{}, lx1{}, ly1{};     // line: target endpoints
        int thickness{};
        unsigned color{};
    };
private:
    std::vector<TargetCommand> pending_;
    TargetCommand target_state() const;
    // a/b/c: logical positions after the draw offset; precise: optional
    // per-vertex reciprocal depth/UV for perspective-correct texturing.
    void triangle_target(const double* x, const double* y, const Vertex* attributes,
                         const PreciseVertex* precise, unsigned clut, bool textured, bool raw, bool blend, bool dither);
    void rectangle_target(int x, int y, int width, int height, int u, int v, unsigned clut, int r, int g, int b, bool textured, bool raw, bool blend);
    void line_target(int x0, int y0, int x1, int y1, unsigned command, bool blend);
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
