#pragma once
// Hardware execution of PrimitiveRenderer (PC extension). A backend owns
// 15-bit pixel surfaces on the graphics card (the 1024x512 VRAM of each
// renderer and its optional high-resolution output target) and executes
// command batches against them. The commands are produced by gpu.cpp with
// the same setup as the software rasterizer, so both paths draw the same
// pixels; pc/shaders/raster.comp is the per-pixel half of that code.
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace turismo {
// One primitive, laid out for the shaders (pc/shaders/common.glsl).
struct GpuCommand {
    enum : std::uint32_t { TriangleFloat = 0, TriangleQ12 = 1, Rectangle = 2, LineTarget = 3, LineVram = 4 };
    enum : std::uint32_t {
        Textured = 1u << 8, Raw = 1u << 9, Blend = 1u << 10, Dither = 1u << 11, Constant = 1u << 12,
        Perspective = 1u << 13, ForceMask = 1u << 14, CheckMask = 1u << 15,
        InclusiveBc = 1u << 16, InclusiveCa = 1u << 17, InclusiveAb = 1u << 18
    };
    enum : std::size_t { X0 = 0, Y0 = 1, X1 = 2, Y1 = 3, Flags = 4, Page = 5, Window = 6, Clut = 7,
                         R = 8, G = 9, B = 10, Color = 11, A0 = 12, A1 = 13, A2 = 14, A3 = 15, Data = 16, Edges = 46 };
    alignas(8) std::array<std::uint32_t, 64> w{};
    void set_int(std::size_t i, int v) { w[i] = static_cast<std::uint32_t>(v); }
    void set_float(std::size_t i, float v);
    void set_int64(std::size_t i, std::int64_t v) { w[i] = static_cast<std::uint32_t>(v); w[i + 1] = static_cast<std::uint32_t>(static_cast<std::uint64_t>(v) >> 32); }
    int x0() const { return int(w[X0]); }
    int y0() const { return int(w[Y0]); }
    int x1() const { return int(w[X1]); }
    int y1() const { return int(w[Y1]); }
};
static_assert(sizeof(GpuCommand) == 256);
// Inclusive pixel rectangle.
struct GpuRect { int x0{}, y0{}, x1{-1}, y1{-1}; bool empty() const { return x1 < x0 || y1 < y0; } };

class GpuBackend {
public:
    using Surface = std::uint32_t; // 0 = none
    virtual ~GpuBackend() = default;
    // A zero-filled width x height surface of 16-bit pixels.
    virtual Surface create_surface(int width, int height) = 0;
    virtual void destroy_surface(Surface) = 0;
    // All operations execute in call order on the graphics card.
    virtual void copy_surface(Surface source, Surface destination) = 0; // same size
    virtual void copy_rect(Surface source, int sx, int sy, Surface destination, int dx, int dy, int width, int height) = 0;
    // Rows wrap at the surface edges like VRAM addressing (x mod width, y mod height).
    virtual void write(Surface, int x, int y, int width, int height, const std::uint16_t* pixels) = 0;
    // Draws commands (bounds inside region) into destination, sampling
    // textures from vram (may be the same surface; the caller splits
    // batches so that no command reads pixels an earlier one wrote).
    virtual void draw(Surface destination, Surface vram, std::span<const GpuCommand> commands, GpuRect region) = 0;
    // Waits for all queued work and copies a rectangle back to the CPU.
    virtual void read(Surface, int x, int y, int width, int height, std::uint16_t* pixels) = 0;
};
// Process-wide backend (set by the Vulkan platform), or null for software.
// Renderers attach to it lazily and move their pixels between CPU and GPU
// when it changes; set_gpu_raster_enabled(false) returns them to the CPU
// rasterizer while the backend stays alive (runtime renderer switch).
GpuBackend* gpu_backend() noexcept;
void set_gpu_backend(GpuBackend*) noexcept;
unsigned gpu_backend_epoch() noexcept;
bool gpu_raster_enabled() noexcept;
void set_gpu_raster_enabled(bool) noexcept;
}
