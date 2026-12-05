#pragma once
#include "formats.hpp"
#include "gpu_backend.hpp"
#include <algorithm>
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
// GPU-side state of one renderer (gpu_backend.hpp). Copying a renderer copies
// its surfaces on the graphics card; a surface of a backend that has since
// gone away is simply forgotten.
struct GpuSurfaces {
    GpuBackend* backend{};
    unsigned epoch{};
    GpuBackend::Surface vram{}, target{};
    int target_width{}, target_height{};
    bool vram_stale{};   // the CPU VRAM copy is older than the surface
    bool alive() const noexcept;
    void release() noexcept;
    GpuSurfaces() = default;
    GpuSurfaces(const GpuSurfaces&);
    GpuSurfaces(GpuSurfaces&&) noexcept;
    GpuSurfaces& operator=(const GpuSurfaces&);
    GpuSurfaces& operator=(GpuSurfaces&&) noexcept;
    ~GpuSurfaces() { release(); }
};
// Primitive renderer. Receives draw packets from the ported game; does not
// execute CPU instructions or emulate GPU registers/timing/DMA. Draws run on
// the CPU (software rasterizer) or, while a GPU backend is active, on the
// graphics card with the same per-pixel rules (gpu_backend.hpp).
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
    // One primitive of a batch: a packet and optional precise vertices
    // (see the two submit overloads).
    struct BatchItem { std::span<const std::uint32_t> words; std::span<const PreciseVertex> precise; };
    // Same result as submitting every item in order. With an output target,
    // large batches set their primitives up on worker threads (PC extension).
    void submit_batch(std::span<const BatchItem> items);
    // False when TURISMO_SERIAL_DRAW=1: draw setup stays on one thread (to
    // check that the parallel paths produce identical frames).
    static bool parallel_draw() noexcept;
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
    // core_height: lines of the original layout that VerticalAnchor places
    // inside the logical frame (240 full screen, 120 a split-screen viewport).
    void set_output_target(int width, int height, int logical_width, int logical_height = 240, int core_height = 240);
    // Maps the logical frame onto a pixel rectangle of the target instead of
    // the whole target (split screen); draws are clipped to the rectangle.
    // set_output_target resets it to the whole target.
    void set_output_viewport(int x, int y, int width, int height, int logical_width, int logical_height, int core_height = 240);
    // Copies another renderer's whole output target into this target at
    // pixel (x, y) (on the graphics card when both run there).
    void copy_target(const PrimitiveRenderer& source, int x, int y);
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
    // Copies a VRAM rectangle of another renderer into this one (on the
    // graphics card when both run there, without a CPU round trip).
    void copy_vram(const PrimitiveRenderer& source, int sx, int sy, int width, int height, int dx, int dy);
    // GPU execution: true while draws run on the graphics card (attaching
    // now if a backend became active). The surfaces are for presentation
    // (Platform); flush_target() makes them current.
    bool on_gpu();
    GpuBackend::Surface gpu_vram_surface() const { return gpu_.vram; }
    GpuBackend::Surface gpu_target_surface() const { return gpu_.target; }
    GpuBackend* gpu_surface_backend() const { return gpu_.backend; }
private:
    struct Vertex { int x{}, y{}, u{}, v{}, r{}, g{}, b{}; };
    std::vector<std::uint16_t> target_;
    int target_width_{}, target_height_{}, logical_width_{320}, logical_height_{240};
    int view_x_{}, view_y_{}, view_width_{}, view_height_{}, core_height_{240};
    double scale_x_{1}, scale_y_{1};
    ScreenAnchor anchor_{ScreenAnchor::Left};
    VerticalAnchor vertical_anchor_{VerticalAnchor::Top};
    double map_x(double logical) const;
    double unmap_x(double target) const;
    double unit_x() const;
    double map_y(double logical) const;
    // Hardware 511-line limit, raised by the extra rows of a taller target
    // frame so a polygon that spans it is judged like one spanning 240 lines.
    int polygon_height_limit() const { return has_output_target() ? 511 + std::max(0, logical_height_ - core_height_) : 511; }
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
    // Target-setup workers of submit_batch: no VRAM, never attach to the
    // graphics card; dry workers only track the drawing state.
    struct WorkerTag {};
    explicit PrimitiveRenderer(WorkerTag) {}
    bool worker_{}, dry_{};
    void copy_target_setup(const PrimitiveRenderer& source);
    TargetCommand target_state() const;
    // GPU execution state (on_gpu()): VRAM draws queued as shader commands,
    // plus the VRAM areas this batch writes and samples, so that a command
    // reading an area an earlier one writes (or the reverse) starts a new
    // batch and the serial result is kept.
    mutable GpuSurfaces gpu_;
    std::vector<GpuCommand> gpu_pending_;
    std::vector<GpuCommand> gpu_converted_;
    std::vector<GpuRect> gpu_written_, gpu_sampled_;
    GpuRect gpu_region_;
    void attach_gpu(GpuBackend*);
    void detach_gpu();
    void flush_gpu();
    void sync_vram() const;
    void flush_cpu_target();
    void queue_vram(GpuCommand&, bool textured, unsigned clut);
    void gpu_triangle(Vertex a, Vertex b, Vertex c, unsigned clut, bool textured, bool raw, bool blend, bool dither);
    void gpu_triangle_precise(const Vertex* v, const PreciseVertex* p, unsigned clut, bool textured, bool raw, bool blend, bool dither);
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
