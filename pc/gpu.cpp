#include "gpu.hpp"
#include <algorithm>
#include <stdexcept>
#include <cstdint>
#include <cmath>
#include <climits>
#include <cstdlib>
#include <condition_variable>
#include <exception>
#include <execution>
#include <memory>
#include <functional>
#include <mutex>
#include <thread>

namespace turismo {
void read_gpu_target(GpuBackend&, GpuBackend::Surface, int width, int height, Image&); // gpu_device.cpp
namespace {
int sign11(unsigned value) { return static_cast<int>((value & 2047) ^ 1024) - 1024; }
std::uint16_t le16(std::span<const std::uint8_t> bytes, std::size_t offset) {
    if (offset > bytes.size() || bytes.size() - offset < 2) throw std::runtime_error("Truncated TIM upload");
    return bytes[offset] | (std::uint16_t(bytes[offset + 1]) << 8);
}
std::uint32_t le32(std::span<const std::uint8_t> bytes, std::size_t offset) {
    return le16(bytes, offset) | (std::uint32_t(le16(bytes, offset + 2)) << 16);
}
// The pixel helpers below run for every fragment, so they are forced inline
// and clamp by value (std::clamp returns a reference, which the 32-bit build
// spills through the stack).
#if defined(_MSC_VER)
#define TURISMO_INLINE __forceinline
#else
#define TURISMO_INLINE inline __attribute__((always_inline))
#endif
TURISMO_INLINE int clamp_int(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
TURISMO_INLINE std::uint16_t rgb(int r, int g, int b) {
    return static_cast<std::uint16_t>(clamp_int(r, 0, 31) | (clamp_int(g, 0, 31) << 5) | (clamp_int(b, 0, 31) << 10));
}
std::uint16_t modulate(std::uint16_t t, int r, int g, int b) {
    return static_cast<std::uint16_t>((t & 0x8000) | rgb(((t & 31) * r) >> 7, (((t >> 5) & 31) * g) >> 7, (((t >> 10) & 31) * b) >> 7));
}
TURISMO_INLINE std::uint16_t quantize(int r,int g,int b,int x,int y,bool dither) {
    // PSX-SPX, "24bit RGB to 15bit RGB Dithering". Coordinates are
    // framebuffer coordinates, after draw offsets, before 5-bit conversion.
    static constexpr int matrix[4][4]={{-4,0,-3,1},{2,-2,3,-1},{-3,1,-4,0},{3,-1,2,-2}};
    const int offset=dither?matrix[y&3][x&3]:0;
    // 0..255 >> 3 is already inside rgb()'s 5-bit range.
    return static_cast<std::uint16_t>((clamp_int(r+offset,0,255)>>3)|((clamp_int(g+offset,0,255)>>3)<<5)|((clamp_int(b+offset,0,255)>>3)<<10));
}
}
PrimitiveRenderer::PrimitiveRenderer() : pixels_(1024 * 512) {}
void PrimitiveRenderer::reset() {
    page_ = window_ = 0;
    clip_left_ = clip_top_ = offset_x_ = offset_y_ = 0;
    clip_right_ = 1023; clip_bottom_ = 511;
    force_mask_ = check_mask_ = false;
}
std::uint16_t PrimitiveRenderer::pixel(int x, int y) const {
    sync_vram();
    return pixels_[std::size_t(y & 511) * 1024 + (x & 1023)];
}
void PrimitiveRenderer::upload(int x, int y, int width, int height, std::span<const std::uint16_t> data) {
    flush_target(); // queued target draws sample the VRAM as it was when they were submitted
    if (width <= 0 || height <= 0 || width > 1024 || height > 512 || data.size() != std::size_t(width) * height)
        throw std::runtime_error("Invalid VRAM image dimensions");
    if (on_gpu()) gpu_.backend->write(gpu_.vram, x & 1023, y & 511, width, height, data.data());
    for (int row = 0; row < height; ++row)
        for (int col = 0; col < width; ++col)
            pixels_[std::size_t((y + row) & 511) * 1024 + ((x + col) & 1023)] = data[std::size_t(row) * width + col];
}
void PrimitiveRenderer::upload_tim(std::span<const std::uint8_t> tim, int clut_xy, int image_xy) {
    if (le32(tim, 0) != 16) throw std::runtime_error("Invalid TIM upload magic");
    auto flags = le32(tim, 4);
    std::size_t pos = 8;
    auto block = [&](int override_xy) {
        auto size = le32(tim, pos);
        if (size < 12 || size > tim.size() - pos) throw std::runtime_error("Invalid TIM upload block");
        int x = le16(tim, pos + 4), y = le16(tim, pos + 6);
        int w = le16(tim, pos + 8), h = le16(tim, pos + 10);
        auto count = std::size_t(w) * h;
        if (count > (size - 12) / 2) throw std::runtime_error("TIM upload pixel count");
        if (override_xy != -1) { x = override_xy & 65535; y = (static_cast<unsigned>(override_xy) >> 16) & 65535; }
        std::vector<std::uint16_t> data(count);
        for (std::size_t i = 0; i < count; ++i) data[i] = le16(tim, pos + 12 + i*2);
        upload(x, y, w, h, data);
        pos += size;
    };
    if (flags & 8) block(clut_xy);
    block(image_xy);
}
std::uint16_t PrimitiveRenderer::sample(int u, int v, unsigned clut) const {
    auto texel_at = [&](int x, int y) { return pixels_[std::size_t(y & 511) * 1024 + (x & 1023)]; };
    int mask_x = (window_ & 31) * 8, mask_y = ((window_ >> 5) & 31) * 8;
    u = ((u & 255) & ~mask_x) | (((window_ >> 10) & 31) * 8 & mask_x);
    v = ((v & 255) & ~mask_y) | (((window_ >> 15) & 31) * 8 & mask_y);
    int base_x = (page_ & 15) * 64, base_y = (page_ & 16) * 16;
    int depth = (page_ >> 7) & 3;
    if (depth == 2) return texel_at(base_x + u, base_y + v);
    if (depth > 2) throw std::runtime_error("Reserved texture depth");
    auto texel = texel_at(base_x + (u >> (depth == 0 ? 2 : 1)), base_y + v);
    unsigned index = depth == 0 ? (texel >> ((u & 3)*4)) & 15 : (texel >> ((u & 1)*8)) & 255;
    return texel_at(static_cast<int>((clut & 63) * 16 + index), static_cast<int>((clut >> 6) & 511));
}
namespace {
TURISMO_INLINE std::uint16_t blend_color(std::uint16_t dst, std::uint16_t color, unsigned page) {
    const int br = dst & 31, bg = (dst >> 5) & 31, bb = (dst >> 10) & 31;
    const int fr = color & 31, fg = (color >> 5) & 31, fb = (color >> 10) & 31;
    int r, g, b;
    switch ((page >> 5) & 3) {
    case 0: r = (br + fr) / 2; g = (bg + fg) / 2; b = (bb + fb) / 2; break;
    case 1: r = std::min(31, br + fr); g = std::min(31, bg + fg); b = std::min(31, bb + fb); break;
    case 2: r = std::max(0, br - fr); g = std::max(0, bg - fg); b = std::max(0, bb - fb); break;
    default: r = std::min(31, br + fr / 4); g = std::min(31, bg + fg / 4); b = std::min(31, bb + fb / 4); break;
    }
    return static_cast<std::uint16_t>((color & 0x8000) | r | (g << 5) | (b << 10));
}
}
void PrimitiveRenderer::put(int x, int y, std::uint16_t color, bool blend) {
    if (x < clip_left_ || x > clip_right_ || y < clip_top_ || y > clip_bottom_ || x < 0 || x >= 1024 || y < 0 || y >= 512) return;
    auto& dst = pixels_[std::size_t(y) * 1024 + x];
    if (check_mask_ && (dst & 0x8000)) return;
    if (blend) color = blend_color(dst, color, page_);
    dst = static_cast<std::uint16_t>(color | (force_mask_ ? 0x8000 : 0));
}
// ---------------------------------------------------------------------------
// PC output target. Logical coordinates use the PS1 pixel convention: pixel
// x covers [x, x+1). A target pixel t is drawn when its centre (t + 0.5),
// mapped back to logical space, lies inside the primitive, so rectangles and
// polygon quads with the same corners cover the same area at any scale.
// Attributes (UV, Gouraud colour) are evaluated at the point that is half a
// logical pixel before that centre and rounded like the hardware's Q12
// interpolators, which reproduces the original texel choice at scale 1.
//
// Draws are set up on the calling thread (so GPU state is captured exactly
// as submitted) and queued; flush_target() rasterizes the queue in parallel
// horizontal bands. Every band replays all commands in submission order, so
// per-pixel ordering, blending and mask tests are the same as serial drawing.
namespace {
class RasterPool {
public:
    static RasterPool& instance() { static RasterPool* pool = new RasterPool; return *pool; } // never destroyed: workers stay parked at exit
    unsigned size() const { return unsigned(workers_) + 1; }
    void run(unsigned count, const std::function<void(unsigned)>& job) {
        if (count <= 1 || workers_ == 0) { for (unsigned i = 0; i < count; ++i) job(i); return; }
        {
            std::lock_guard<std::mutex> lock(mutex_);
            job_ = &job; count_ = count; next_ = 0; done_ = 0; ++generation_;
        }
        wake_.notify_all();
        work();
        std::unique_lock<std::mutex> lock(mutex_);
        finished_.wait(lock, [&] { return done_ == count_; });
        job_ = nullptr;
    }
private:
    RasterPool() {
        // A native 1080p race frame needs ~40 ms of single-thread raster
        // work, so four threads finish it well inside the 33 ms race frame.
        // More threads finish no sooner in practice but share cores with
        // their SMT siblings and burn far more total CPU (measured at 1080p
        // on 6 cores / 12 threads: 4 threads ~63 ms CPU per frame, 12
        // threads ~97 ms). hardware_concurrency() counts SMT threads, so
        // half of it approximates the physical cores.
        unsigned n = std::clamp(std::thread::hardware_concurrency() / 2, 1u, 4u);
        if (const char* forced = std::getenv("TURISMO_RASTER_THREADS")) n = std::clamp(unsigned(std::atoi(forced)), 1u, 64u);
        workers_ = n - 1;
        for (unsigned i = 1; i < n; ++i) std::thread([this] { loop(); }).detach();
    }
    void loop() {
        unsigned seen = 0;
        for (;;) {
            {
                std::unique_lock<std::mutex> lock(mutex_);
                wake_.wait(lock, [&] { return generation_ != seen; });
                seen = generation_;
            }
            work();
        }
    }
    void work() {
        for (;;) {
            const std::function<void(unsigned)>* job; unsigned index;
            {
                std::lock_guard<std::mutex> lock(mutex_);
                if (!job_ || next_ >= count_) return;
                job = job_; index = next_++;
            }
            (*job)(index);
            std::lock_guard<std::mutex> lock(mutex_);
            if (++done_ == count_) finished_.notify_all();
        }
    }
    std::mutex mutex_;
    std::condition_variable wake_, finished_;
    const std::function<void(unsigned)>* job_{};
    unsigned count_{}, next_{}, done_{}, generation_{}, workers_{};
};
struct Band {
    std::uint16_t* target; int width;
    const std::uint16_t* vram;
    int y0, y1;
};
TURISMO_INLINE std::uint16_t vram_at(const std::uint16_t* vram, int x, int y) { return vram[std::size_t(y & 511) * 1024 + (x & 1023)]; }
TURISMO_INLINE void store(const PrimitiveRenderer::TargetCommand& c, std::uint16_t& dst, std::uint16_t color, bool blend) {
    if (c.check_mask && (dst & 0x8000)) return;
    if (blend) color = blend_color(dst, color, c.page);
    dst = static_cast<std::uint16_t>(color | (c.force_mask ? 0x8000 : 0));
}
// floor() for the rasterizer's hot loops: exact for |v| < 2^31 (all target
// coordinates and attributes), without the CRT call std::floor costs on
// SSE2-only x64 builds. Out-of-range and NaN inputs give INT_MIN exactly as
// int(std::floor(v)) does there, and every caller clamps the result.
TURISMO_INLINE int floor_int(double v) { const int i = int(v); return i - (double(i) > v); }
// Texture addressing state of one command, decoded once per band instead of
// per pixel. PS1 texture-window and CLUT addressing.
struct TextureSampler {
    const std::uint16_t* vram;
    int and_x, or_x, and_y, or_y, base_x, base_y, depth, clut_x, clut_y;
    TextureSampler(const std::uint16_t* vram, unsigned page, unsigned window, unsigned clut) : vram(vram) {
        const int mask_x = (window & 31) * 8, mask_y = ((window >> 5) & 31) * 8;
        and_x = 255 & ~mask_x; or_x = ((window >> 10) & 31) * 8 & mask_x;
        and_y = 255 & ~mask_y; or_y = ((window >> 15) & 31) * 8 & mask_y;
        base_x = (page & 15) * 64; base_y = (page & 16) * 16; depth = (page >> 7) & 3;
        clut_x = int((clut & 63) * 16); clut_y = int((clut >> 6) & 511);
    }
    TURISMO_INLINE std::uint16_t operator()(int u, int v) const {
        u = (u & and_x) | or_x; v = (v & and_y) | or_y;
        if (depth == 0) {
            const auto texel = vram_at(vram, base_x + (u >> 2), base_y + v);
            return vram_at(vram, clut_x + ((texel >> ((u & 3) * 4)) & 15), clut_y);
        }
        if (depth == 1) {
            const auto texel = vram_at(vram, base_x + (u >> 1), base_y + v);
            return vram_at(vram, clut_x + ((texel >> ((u & 1) * 8)) & 255), clut_y);
        }
        if (depth == 2) return vram_at(vram, base_x + u, base_y + v);
        return 0; // reserved depth: rejected when the command was queued
    }
};
// The row loop is specialised on the command's shading so the per-pixel path
// carries no mode branches. Each row's span is solved exactly from the three
// integer edge functions (top-left rule included), so pixels are not tested
// one by one; attributes still start at the row's conservative span start
// and advance by repeated addition, as the reference loop did, so every
// pixel sees bit-identical attribute values.
template <bool Textured, bool Gouraud, bool Perspective>
void raster_triangle_rows(const PrimitiveRenderer::TargetCommand& c, const Band& band, int y0, int y1) {
    constexpr std::int64_t subpixel = 256, half = subpixel / 2;
    const std::int64_t ax = c.px[0], ay = c.py[0], bx = c.px[1], by = c.py[1], cx = c.px[2], cy = c.py[2];
    auto edge = [](std::int64_t px, std::int64_t py, std::int64_t rx, std::int64_t ry, std::int64_t x, std::int64_t y) {
        return (rx - px) * (y - py) - (ry - py) * (x - px);
    };
    // Per-pixel x steps of the three edge functions (bc, ca, ab). A pixel is
    // inside when every edge value reaches its threshold: 0 on an inclusive
    // (top-left) edge, 1 on an exclusive one (the values are integers).
    const std::int64_t step[3] = {-(cy - by) * subpixel, -(ay - cy) * subpixel, -(by - ay) * subpixel};
    const std::int64_t threshold[3] = {c.bc ? 0 : 1, c.ca ? 0 : 1, c.ab ? 0 : 1};
    const auto& pr = c.plane[0]; const auto& pg = c.plane[1]; const auto& pb = c.plane[2];
    const auto& pu = c.plane[3]; const auto& pv = c.plane[4]; const auto& pw = c.plane[5];
    const TextureSampler texture(band.vram, c.page, c.window, c.textured ? c.clut : 0);
    const int span = c.x1 - c.x0;
    // Triangles within +-2^24 sub-pixels (+-65536 target pixels) keep every
    // edge value, step and k * step product below 2^53.
    constexpr std::int64_t limit = std::int64_t(1) << 24;
    bool small = span < 65536;
    for (int i = 0; i < 3; ++i) small = small && c.px[i] > -limit && c.px[i] < limit && c.py[i] > -limit && c.py[i] < limit;
    const double dax = double(ax), day = double(ay), dbx = double(bx), dby = double(by), dcx = double(cx), dcy = double(cy);
    const double dbcx = dcx - dbx, dbcy = dcy - dby, dcax = dax - dcx, dcay = day - dcy, dabx = dbx - dax, daby = dby - day;
    const double dsx0 = double(c.x0) * subpixel + half;
    const double dstep[3] = {double(step[0]), double(step[1]), double(step[2])};
    for (int y = y0; y <= y1; ++y) {
        // origin: conservative start (edges >= 0), where attributes begin.
        // first..last: the exact covered run.
        std::int64_t origin = 0, first = 0, last = span;
        bool empty = false;
        if (small) {
            // Same integer edge arithmetic in doubles: every value here stays
            // below 2^53, so it is exact, and the 32-bit build avoids its
            // 64-bit multiply/divide helper calls. Quotients come from one
            // division and are corrected to the exact integer bound.
            const double dy = double(y) * subpixel + half;
            const double ed[3] = {dbcx * (dy - dby) - dbcy * (dsx0 - dbx), dcax * (dy - dcy) - dcay * (dsx0 - dcx),
                                  dabx * (dy - day) - daby * (dsx0 - dax)};
            const double cap = double(span) + 1;
            auto smallest = [&](double need, double s) { // least k >= 0 with k * s >= need (need > 0, s > 0)
                const double q = need / s;
                if (q >= cap) return span + 1;
                int k = int(q);
                while (k > 0 && (k - 1) * s >= need) --k;
                while (k * s < need) ++k;
                return k;
            };
            auto largest = [&](double have, double m) { // greatest k with k * m <= have (have >= 0, m > 0)
                const double q = have / m;
                if (q >= cap) return span + 1;
                int k = int(q);
                while (k > 0 && k * m > have) --k;
                while ((k + 1) * m <= have) ++k;
                return k;
            };
            for (int i = 0; i < 3 && !empty; ++i) {
                const double s = dstep[i], t = double(threshold[i]), e = ed[i];
                if (s > 0) {
                    if (e < 0) origin = std::max<std::int64_t>(origin, smallest(-e, s));
                    if (e < t) first = std::max<std::int64_t>(first, smallest(t - e, s));
                } else if (s < 0) {
                    if (e < t) empty = true; else last = std::min<std::int64_t>(last, largest(e - t, -s));
                } else if (e < t) empty = true;
            }
        } else {
            const std::int64_t sx0 = std::int64_t(c.x0) * subpixel + half, sy = std::int64_t(y) * subpixel + half;
            const std::int64_t e[3] = {edge(bx, by, cx, cy, sx0, sy), edge(cx, cy, ax, ay, sx0, sy), edge(ax, ay, bx, by, sx0, sy)};
            for (int i = 0; i < 3 && !empty; ++i) {
                const std::int64_t s = step[i], t = threshold[i];
                if (s > 0) {
                    if (e[i] < 0) origin = std::max(origin, (-e[i] + s - 1) / s);
                    if (e[i] < t) first = std::max(first, (t - e[i] + s - 1) / s);
                } else if (s < 0) {
                    if (e[i] < t) empty = true; else last = std::min(last, (e[i] - t) / -s);
                } else if (e[i] < t) empty = true;
            }
        }
        if (empty || first > last) continue;
        const int xs = c.x0 + int(origin);
        const double fy = y + c.sample_y, fx = xs + c.sample_x;
        double r = 0, g = 0, bl = 0, u = 0, v = 0, w = 0;
        if constexpr (Gouraud) { r = pr[2] + fx * pr[0] + fy * pr[1]; g = pg[2] + fx * pg[0] + fy * pg[1]; bl = pb[2] + fx * pb[0] + fy * pb[1]; }
        if constexpr (Textured) {
            u = pu[2] + fx * pu[0] + fy * pu[1]; v = pv[2] + fx * pv[0] + fy * pv[1];
            if constexpr (Perspective) w = pw[2] + fx * pw[0] + fy * pw[1];
        }
        auto advance = [&] {
            if constexpr (Gouraud) { r += pr[0]; g += pg[0]; bl += pb[0]; }
            if constexpr (Textured) { u += pu[0]; v += pv[0]; if constexpr (Perspective) w += pw[0]; }
        };
        for (std::int64_t k = origin; k < first; ++k) advance();
        std::uint16_t* row = band.target + std::size_t(y) * band.width;
        const int dither_row = y & 3;
        for (int x = c.x0 + int(first), xe = c.x0 + int(last); x <= xe; ++x, advance()) {
            int ir = c.r, ig = c.g, ib = c.b;
            if constexpr (Gouraud) {
                ir = clamp_int(floor_int(r + 0.5), 0, 255);
                ig = clamp_int(floor_int(g + 0.5), 0, 255);
                ib = clamp_int(floor_int(bl + 0.5), 0, 255);
            }
            auto& dst = row[x];
            if constexpr (Textured) {
                double fu = u, fv = v;
                if constexpr (Perspective) { if (w > 0) { const double inv = 1.0 / w; fu *= inv; fv *= inv; } }
                const int tu = clamp_int(floor_int(fu + 0.5), c.umin, c.umax);
                const int tv = clamp_int(floor_int(fv + 0.5), c.vmin, c.vmax);
                const auto color = texture(tu, tv);
                if (color == 0) continue;
                const auto shaded = c.raw ? color : std::uint16_t((color & 0x8000) | quantize(((color & 31) * ir) >> 4, (((color >> 5) & 31) * ig) >> 4, (((color >> 10) & 31) * ib) >> 4, x, dither_row, c.dither));
                store(c, dst, shaded, c.blend && (color & 0x8000));
            } else store(c, dst, quantize(ir, ig, ib, x, dither_row, c.dither), c.blend);
        }
    }
}
void raster_triangle(const PrimitiveRenderer::TargetCommand& c, const Band& band) {
    const int y0 = std::max(c.y0, band.y0), y1 = std::min(c.y1, band.y1);
    if (y0 > y1) return;
    const bool gouraud = !c.constant_color;
    if (!c.textured) {
        if (gouraud) raster_triangle_rows<false, true, false>(c, band, y0, y1);
        else raster_triangle_rows<false, false, false>(c, band, y0, y1);
    } else if (c.perspective) {
        if (gouraud) raster_triangle_rows<true, true, true>(c, band, y0, y1);
        else raster_triangle_rows<true, false, true>(c, band, y0, y1);
    } else {
        if (gouraud) raster_triangle_rows<true, true, false>(c, band, y0, y1);
        else raster_triangle_rows<true, false, false>(c, band, y0, y1);
    }
}
void raster_rectangle(const PrimitiveRenderer::TargetCommand& c, const Band& band) {
    const int y0 = std::max(c.y0, band.y0), y1 = std::min(c.y1, band.y1);
    if (y0 > y1) return;
    const TextureSampler texture(band.vram, c.page, c.window, c.textured ? c.clut : 0);
    for (int ty = y0; ty <= y1; ++ty) {
        const int row = clamp_int(floor_int((ty + 0.5) * c.row_scale + c.row_offset), 0, c.height - 1);
        std::uint16_t* line = band.target + std::size_t(ty) * band.width;
        for (int tx = c.x0; tx <= c.x1; ++tx) {
            const int col = clamp_int(floor_int((tx + 0.5) * c.col_scale + c.col_offset), 0, c.width - 1);
            std::uint16_t color = c.textured
                ? texture(c.u + ((c.page & 0x1000) ? -col : col), c.v + ((c.page & 0x2000) ? -row : row))
                : rgb(c.r >> 3, c.g >> 3, c.b >> 3);
            if (c.textured && color == 0) continue;
            bool semi = c.blend && (!c.textured || (color & 0x8000));
            if (c.textured && !c.raw) color = modulate(color, c.r, c.g, c.b);
            store(c, line[tx], color, semi);
        }
    }
}
void raster_line(const PrimitiveRenderer::TargetCommand& c, const Band& band) {
    const int steps = std::max(1, int(std::ceil(std::max(std::abs(c.lx1 - c.lx0), std::abs(c.ly1 - c.ly0)))));
    int last_x = INT_MIN, last_y = INT_MIN;
    for (int i = 0; i <= steps; ++i) {
        const double t = double(i) / steps;
        const int cx = int(std::floor(c.lx0 + (c.lx1 - c.lx0) * t - c.thickness * 0.5 + 0.5));
        const int cy = int(std::floor(c.ly0 + (c.ly1 - c.ly0) * t - c.thickness * 0.5 + 0.5));
        if (cx == last_x && cy == last_y) continue;
        last_x = cx; last_y = cy;
        for (int py = std::max(cy, std::max(c.y0, band.y0)); py < cy + c.thickness && py <= std::min(c.y1, band.y1); ++py)
            for (int px = std::max(cx, c.x0); px < cx + c.thickness && px <= c.x1; ++px)
                store(c, band.target[std::size_t(py) * band.width + px],
                      quantize(c.color & 255, (c.color >> 8) & 255, (c.color >> 16) & 255, px, py, c.dither), c.blend);
    }
}
}
void PrimitiveRenderer::set_output_target(int width, int height, int logical_width, int logical_height, int core_height) {
    if (width <= 0 || height <= 0 || width > 16384 || height > 16384 || logical_width < 320 || logical_width > 1024 ||
        core_height < 120 || core_height > 240 || logical_height < core_height || logical_height > 1024)
        throw std::invalid_argument("Invalid output target");
    view_x_ = view_y_ = 0; view_width_ = width; view_height_ = height; core_height_ = core_height;
    flush_target();
    if (on_gpu()) {
        // The target lives on the graphics card only; same size keeps it.
        if (!gpu_.target || gpu_.target_width != width || gpu_.target_height != height) {
            if (gpu_.target) gpu_.backend->destroy_surface(gpu_.target);
            gpu_.target = gpu_.backend->create_surface(width, height);
            gpu_.target_width = width; gpu_.target_height = height;
        }
        target_.clear();
        target_width_ = width; target_height_ = height; logical_width_ = logical_width;
        logical_height_ = logical_height;
        scale_x_ = double(width) / logical_width; scale_y_ = double(height) / logical_height;
        return;
    }
    if (width != target_width_ || height != target_height_) target_.assign(std::size_t(width) * height, 0);
    target_width_ = width; target_height_ = height; logical_width_ = logical_width;
    logical_height_ = logical_height;
    scale_x_ = double(width) / logical_width; scale_y_ = double(height) / logical_height;
}
void PrimitiveRenderer::set_output_viewport(int x, int y, int width, int height, int logical_width, int logical_height, int core_height) {
    if (!has_output_target() || x < 0 || y < 0 || width <= 0 || height <= 0 || x + width > target_width_ || y + height > target_height_ ||
        logical_width < 320 || logical_width > 1024 || core_height < 120 || core_height > 240 || logical_height < core_height || logical_height > 1024)
        throw std::invalid_argument("Invalid output viewport");
    // Queued draws already hold target pixel positions: no flush needed.
    view_x_ = x; view_y_ = y; view_width_ = width; view_height_ = height; core_height_ = core_height;
    logical_width_ = logical_width; logical_height_ = logical_height;
    scale_x_ = double(width) / logical_width; scale_y_ = double(height) / logical_height;
}
void PrimitiveRenderer::clear_output_target() {
    pending_.clear();
    if (gpu_.target) {
        if (gpu_.alive()) gpu_.backend->destroy_surface(gpu_.target);
        gpu_.target = 0; gpu_.target_width = gpu_.target_height = 0;
    }
    target_.clear(); target_.shrink_to_fit();
    target_width_ = target_height_ = 0; logical_width_ = 320; logical_height_ = 240; scale_x_ = scale_y_ = 1;
    view_x_ = view_y_ = view_width_ = view_height_ = 0; core_height_ = 240;
    anchor_ = ScreenAnchor::Left; vertical_anchor_ = VerticalAnchor::Top;
}
PrimitiveRenderer PrimitiveRenderer::without_target() const {
    sync_vram();
    PrimitiveRenderer copy;
    copy.pixels_ = pixels_;
    copy.page_ = page_; copy.window_ = window_;
    copy.clip_left_ = clip_left_; copy.clip_top_ = clip_top_; copy.clip_right_ = clip_right_; copy.clip_bottom_ = clip_bottom_;
    copy.offset_x_ = offset_x_; copy.offset_y_ = offset_y_;
    copy.force_mask_ = force_mask_; copy.check_mask_ = check_mask_;
    return copy;
}
// The viewport origin is 0 except in split screen (x + 0 is exact, so a
// whole-target frame maps bit for bit as before).
double PrimitiveRenderer::map_x(double logical) const {
    switch (anchor_) {
    case ScreenAnchor::Center: return view_x_ + (logical + (logical_width_ - 320) * 0.5) * scale_x_;
    case ScreenAnchor::Right: return view_x_ + (logical + (logical_width_ - 320)) * scale_x_;
    case ScreenAnchor::Stretch: return view_x_ + logical * view_width_ / 320.0;
    default: return view_x_ + logical * scale_x_;
    }
}
double PrimitiveRenderer::unmap_x(double target) const {
    target -= view_x_;
    switch (anchor_) {
    case ScreenAnchor::Center: return target / scale_x_ - (logical_width_ - 320) * 0.5;
    case ScreenAnchor::Right: return target / scale_x_ - (logical_width_ - 320);
    case ScreenAnchor::Stretch: return target * 320.0 / view_width_;
    default: return target / scale_x_;
    }
}
double PrimitiveRenderer::map_y(double logical) const {
    const double extra = logical_height_ - core_height_;
    const double shift = vertical_anchor_ == VerticalAnchor::Middle ? extra * 0.5 : vertical_anchor_ == VerticalAnchor::Bottom ? extra : 0.0;
    return view_y_ + (logical + shift) * scale_y_;
}
double PrimitiveRenderer::unmap_y(double target) const { return (target - view_y_) / scale_y_ - ((map_y(0) - view_y_) / scale_y_); }
double PrimitiveRenderer::unit_x() const {
    return anchor_ == ScreenAnchor::Stretch ? view_width_ / 320.0 : scale_x_;
}
PrimitiveRenderer::TargetBounds PrimitiveRenderer::target_clip() const {
    auto first = [](double edge) { return int(std::ceil(edge - 0.5)); };
    TargetBounds b{first(map_x(clip_left_)), first(map_y(clip_top_)),
                   first(map_x(clip_right_ + 1.0)) - 1, first(map_y(clip_bottom_ + 1.0)) - 1};
    b.x0 = std::max(b.x0, view_x_); b.y0 = std::max(b.y0, view_y_);
    b.x1 = std::min(b.x1, view_x_ + view_width_ - 1); b.y1 = std::min(b.y1, view_y_ + view_height_ - 1);
    return b;
}
PrimitiveRenderer::TargetCommand PrimitiveRenderer::target_state() const {
    TargetCommand c;
    c.page = page_; c.window = window_; c.force_mask = force_mask_; c.check_mask = check_mask_;
    return c;
}
void PrimitiveRenderer::triangle_target(const double* lx, const double* ly, const Vertex* iv, const PreciseVertex* pv,
                                        unsigned clut, bool textured, bool raw, bool blend, bool dither) {
    if (dry_) return;
    constexpr int subpixel = 256;
    if (textured && ((page_ >> 7) & 3) == 3) throw std::runtime_error("Reserved texture depth");
    double X[3], Y[3];
    std::int64_t qx[3], qy[3];
    for (int i = 0; i < 3; ++i) {
        if (!std::isfinite(lx[i]) || !std::isfinite(ly[i])) return;
        X[i] = map_x(lx[i]); Y[i] = map_y(ly[i]);
        if (std::abs(X[i]) > 1e6 || std::abs(Y[i]) > 1e6) return;
        qx[i] = std::llround(X[i] * subpixel); qy[i] = std::llround(Y[i] * subpixel);
    }
    auto area = (qx[1] - qx[0]) * (qy[2] - qy[0]) - (qy[1] - qy[0]) * (qx[2] - qx[0]);
    if (area == 0) return;
    int order[3] = {0, 1, 2};
    if (area < 0) std::swap(order[1], order[2]);
    TargetCommand c = target_state();
    c.kind = TargetCommand::Kind::Triangle;
    for (int i = 0; i < 3; ++i) { c.px[i] = qx[order[i]]; c.py[i] = qy[order[i]]; }
    auto top_left = [&](int p, int r) { return c.py[r] < c.py[p] || (c.py[r] == c.py[p] && c.px[r] > c.px[p]); };
    c.ab = top_left(0, 1); c.bc = top_left(1, 2); c.ca = top_left(2, 0);
    const auto bounds = target_clip();
    auto lowest = [](double v) { return int(std::floor(v - 0.5)); };
    c.x0 = std::max(bounds.x0, lowest(std::min({X[0], X[1], X[2]})));
    c.x1 = std::min(bounds.x1, lowest(std::max({X[0], X[1], X[2]})) + 1);
    c.y0 = std::max(bounds.y0, lowest(std::min({Y[0], Y[1], Y[2]})));
    c.y1 = std::min(bounds.y1, lowest(std::max({Y[0], Y[1], Y[2]})) + 1);
    if (c.x0 > c.x1 || c.y0 > c.y1) return;
    // Attribute planes over target coordinates, from the unrounded positions.
    const double det = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0]);
    if (det == 0) return;
    auto plane = [&](double* out, double a0, double a1, double a2) {
        out[0] = ((a1 - a0) * (Y[2] - Y[0]) - (a2 - a0) * (Y[1] - Y[0])) / det;
        out[1] = ((a2 - a0) * (X[1] - X[0]) - (a1 - a0) * (X[2] - X[0])) / det;
        out[2] = a0 - X[0] * out[0] - Y[0] * out[1];
    };
    c.clut = clut; c.textured = textured; c.raw = raw; c.blend = blend; c.dither = dither;
    c.constant_color = (iv[0].r == iv[1].r && iv[0].r == iv[2].r && iv[0].g == iv[1].g && iv[0].g == iv[2].g &&
                        iv[0].b == iv[1].b && iv[0].b == iv[2].b) || (textured && raw);
    c.r = iv[0].r; c.g = iv[0].g; c.b = iv[0].b;
    if (!c.constant_color) {
        plane(c.plane[0], iv[0].r, iv[1].r, iv[2].r); plane(c.plane[1], iv[0].g, iv[1].g, iv[2].g); plane(c.plane[2], iv[0].b, iv[1].b, iv[2].b);
    }
    if (textured) {
        double u[3], v[3], w[3] = {1, 1, 1};
        for (int i = 0; i < 3; ++i) { u[i] = pv ? pv[i].u : iv[i].u; v[i] = pv ? pv[i].v : iv[i].v; }
        if (pv) {
            for (int i = 0; i < 3; ++i) w[i] = pv[i].inv_z;
            c.perspective = w[0] > 0 && w[1] > 0 && w[2] > 0 && std::isfinite(w[0] + w[1] + w[2]);
            if (!c.perspective) w[0] = w[1] = w[2] = 1;
            else {
                // Keep w near 1 so the planes stay well conditioned.
                const double scale = 3.0 / (w[0] + w[1] + w[2]);
                for (auto& value : w) value *= scale;
            }
        }
        plane(c.plane[3], u[0] * w[0], u[1] * w[1], u[2] * w[2]);
        plane(c.plane[4], v[0] * w[0], v[1] * w[1], v[2] * w[2]);
        if (c.perspective) plane(c.plane[5], w[0], w[1], w[2]);
        c.umin = int(std::floor(std::min({u[0], u[1], u[2]}) + 0.5)); c.umax = int(std::floor(std::max({u[0], u[1], u[2]}) + 0.5));
        c.vmin = int(std::floor(std::min({v[0], v[1], v[2]}) + 0.5)); c.vmax = int(std::floor(std::max({v[0], v[1], v[2]}) + 0.5));
    }
    // Attribute sample offset: half a logical pixel before the target centre.
    c.sample_x = 0.5 - 0.5 * unit_x(); c.sample_y = 0.5 - 0.5 * scale_y_;
    pending_.push_back(c);
}
void PrimitiveRenderer::rectangle_target(int x, int y, int width, int height, int u, int v, unsigned clut, int r, int g, int b, bool textured, bool raw, bool blend) {
    if (dry_) return;
    if (width <= 0 || height <= 0) return;
    if (textured && ((page_ >> 7) & 3) == 3) throw std::runtime_error("Reserved texture depth");
    const auto bounds = target_clip();
    auto first = [](double edge) { return int(std::ceil(edge - 0.5)); };
    TargetCommand c = target_state();
    c.kind = TargetCommand::Kind::Rectangle;
    c.x0 = std::max(bounds.x0, first(map_x(x))); c.x1 = std::min(bounds.x1, first(map_x(double(x) + width)) - 1);
    c.y0 = std::max(bounds.y0, first(map_y(y))); c.y1 = std::min(bounds.y1, first(map_y(double(y) + height)) - 1);
    if (c.x0 > c.x1 || c.y0 > c.y1) return;
    // unmap_x is affine: logical = target * scale + offset.
    const double origin = unmap_x(0);
    c.col_scale = unmap_x(1) - origin; c.col_offset = origin - x;
    c.row_scale = 1.0 / scale_y_; c.row_offset = unmap_y(0) - y;
    c.u = u; c.v = v; c.width = width; c.height = height; c.clut = clut;
    c.r = r; c.g = g; c.b = b; c.textured = textured; c.raw = raw; c.blend = blend;
    pending_.push_back(c);
}
void PrimitiveRenderer::line_target(int x0, int y0, int x1, int y1, unsigned command, bool blend) {
    if (dry_) return;
    // Lines keep a thickness of one logical pixel; endpoints are pixel centres.
    TargetCommand c = target_state();
    c.kind = TargetCommand::Kind::Line;
    c.lx0 = map_x(x0 + 0.5); c.ly0 = map_y(y0 + 0.5); c.lx1 = map_x(x1 + 0.5); c.ly1 = map_y(y1 + 0.5);
    c.thickness = blend ? 1 : std::max(1, int(std::lround(std::min(unit_x(), scale_y_))));
    const auto bounds = target_clip();
    c.x0 = bounds.x0; c.y0 = bounds.y0; c.x1 = bounds.x1; c.y1 = bounds.y1;
    if (c.x0 > c.x1 || c.y0 > c.y1) return;
    c.color = command; c.blend = blend; c.dither = (page_ & 0x200) != 0;
    pending_.push_back(c);
}
void PrimitiveRenderer::copy_target_setup(const PrimitiveRenderer& s) {
    target_width_ = s.target_width_; target_height_ = s.target_height_;
    logical_width_ = s.logical_width_; logical_height_ = s.logical_height_;
    scale_x_ = s.scale_x_; scale_y_ = s.scale_y_; anchor_ = s.anchor_; vertical_anchor_ = s.vertical_anchor_;
    view_x_ = s.view_x_; view_y_ = s.view_y_; view_width_ = s.view_width_; view_height_ = s.view_height_; core_height_ = s.core_height_;
    page_ = s.page_; window_ = s.window_;
    clip_left_ = s.clip_left_; clip_top_ = s.clip_top_; clip_right_ = s.clip_right_; clip_bottom_ = s.clip_bottom_;
    offset_x_ = s.offset_x_; offset_y_ = s.offset_y_; force_mask_ = s.force_mask_; check_mask_ = s.check_mask_;
}
bool PrimitiveRenderer::parallel_draw() noexcept {
    static const bool parallel = [] { const char* serial = std::getenv("TURISMO_SERIAL_DRAW"); return !(serial && *serial == '1'); }();
    return parallel;
}
void PrimitiveRenderer::submit_batch(std::span<const BatchItem> items) {
    auto run = [](PrimitiveRenderer& r, std::span<const BatchItem> part) {
        for (const auto& item : part) {
            if (item.precise.empty()) r.submit(item.words);
            else r.submit(item.words, item.precise);
        }
    };
    // Target primitives are set up independently of each other: only the
    // drawing state (texture page, clip, offset, mask) carries from one
    // packet to the next. A dry pass tracks that state to each chunk start,
    // workers set the chunks up in parallel, and their queued commands are
    // appended in submission order, so the result equals the serial loop.
    constexpr std::size_t min_chunk = 256;
    static const unsigned threads = std::max(1u, std::thread::hardware_concurrency());
    const std::size_t chunks = std::min<std::size_t>(threads, items.size() / min_chunk);
    if (worker_ || !has_output_target() || chunks < 2 || !parallel_draw()) { run(*this, items); return; }
    on_gpu(); // attach before workers read the setup
    struct Workers { std::mutex lock; std::vector<std::unique_ptr<PrimitiveRenderer>> list; };
    static Workers pool;
    std::lock_guard guard(pool.lock);
    while (pool.list.size() < chunks + 1) {
        pool.list.push_back(std::unique_ptr<PrimitiveRenderer>(new PrimitiveRenderer(WorkerTag{})));
        pool.list.back()->worker_ = true;
    }
    std::vector<std::span<const BatchItem>> parts(chunks);
    const std::size_t per = (items.size() + chunks - 1) / chunks;
    for (std::size_t k = 0; k < chunks; ++k) parts[k] = items.subspan(std::min(items.size(), k * per)).first(std::min(per, items.size() - std::min(items.size(), k * per)));
    PrimitiveRenderer& tracker = *pool.list[chunks];
    tracker.copy_target_setup(*this); tracker.dry_ = true;
    for (std::size_t k = 0; k < chunks; ++k) {
        auto& worker = *pool.list[k];
        worker.copy_target_setup(tracker); worker.dry_ = false; worker.pending_.clear();
        run(tracker, parts[k]);
    }
    std::vector<std::exception_ptr> errors(chunks);
    std::vector<std::size_t> order(chunks);
    for (std::size_t k = 0; k < chunks; ++k) order[k] = k;
    std::for_each(std::execution::par, order.begin(), order.end(), [&](std::size_t k) {
        try { run(*pool.list[k], parts[k]); } catch (...) { errors[k] = std::current_exception(); }
    });
    // A serial loop stops at the first failing packet: keep everything queued
    // before it, then report it.
    for (std::size_t k = 0; k < chunks; ++k) {
        auto& queued = pool.list[k]->pending_;
        pending_.insert(pending_.end(), queued.begin(), queued.end());
        if (errors[k]) std::rethrow_exception(errors[k]);
    }
    page_ = tracker.page_; window_ = tracker.window_;
    clip_left_ = tracker.clip_left_; clip_top_ = tracker.clip_top_; clip_right_ = tracker.clip_right_; clip_bottom_ = tracker.clip_bottom_;
    offset_x_ = tracker.offset_x_; offset_y_ = tracker.offset_y_; force_mask_ = tracker.force_mask_; check_mask_ = tracker.check_mask_;
}
void PrimitiveRenderer::flush_target() {
    if (on_gpu()) { flush_gpu(); return; }
    flush_cpu_target();
}
void PrimitiveRenderer::flush_cpu_target() {
    if (pending_.empty() || !has_output_target() || gpu_.backend) { pending_.clear(); return; }
    auto& pool = RasterPool::instance();
    const unsigned bands = std::min<unsigned>(unsigned(target_height_), pool.size() * 4);
    const int band_height = (target_height_ + int(bands) - 1) / int(bands);
    const std::function<void(unsigned)> job = [&](unsigned index) {
        Band band{target_.data(), target_width_, pixels_.data(), int(index) * band_height,
                  std::min(target_height_, int(index + 1) * band_height) - 1};
        if (band.y0 > band.y1) return;
        for (const auto& c : pending_) {
            if (c.y1 < band.y0 || c.y0 > band.y1) continue;
            switch (c.kind) {
            case TargetCommand::Kind::Triangle: raster_triangle(c, band); break;
            case TargetCommand::Kind::Rectangle: raster_rectangle(c, band); break;
            case TargetCommand::Kind::Line: raster_line(c, band); break;
            }
        }
    };
    pool.run(bands, job);
    pending_.clear();
}
void PrimitiveRenderer::put_display_pixels(int x, int y, int width, int height, std::span<const std::uint16_t> data) {
    if (!has_output_target()) { upload(x, y, width, height, data); return; }
    if (width <= 0 || height <= 0 || data.size() != std::size_t(width) * height) throw std::runtime_error("Invalid display image dimensions");
    flush_target();
    if (gpu_.backend && gpu_.alive() && gpu_.target) {
        auto first = [](double edge) { return int(std::ceil(edge - 0.5)); };
        int x0 = std::max(0, first(map_x(x))), x1 = std::min(target_width_ - 1, first(map_x(double(x) + width)) - 1);
        int y0 = std::max(0, first(map_y(y))), y1 = std::min(target_height_ - 1, first(map_y(double(y) + height)) - 1);
        if (x0 > x1 || y0 > y1) return;
        std::vector<std::uint16_t> block(std::size_t(x1 - x0 + 1) * (y1 - y0 + 1));
        for (int ty = y0; ty <= y1; ++ty) {
            const int row = std::clamp(int(std::floor(unmap_y(ty + 0.5) - y)), 0, height - 1);
            for (int tx = x0; tx <= x1; ++tx) {
                const int col = std::clamp(int(std::floor(unmap_x(tx + 0.5) - x)), 0, width - 1);
                block[std::size_t(ty - y0) * (x1 - x0 + 1) + (tx - x0)] = data[std::size_t(row) * width + col];
            }
        }
        gpu_.backend->write(gpu_.target, x0, y0, x1 - x0 + 1, y1 - y0 + 1, block.data());
        return;
    }
    auto first = [](double edge) { return int(std::ceil(edge - 0.5)); };
    int x0 = std::max(0, first(map_x(x))), x1 = std::min(target_width_ - 1, first(map_x(double(x) + width)) - 1);
    int y0 = std::max(0, first(map_y(y))), y1 = std::min(target_height_ - 1, first(map_y(double(y) + height)) - 1);
    for (int ty = y0; ty <= y1; ++ty) {
        const int row = std::clamp(int(std::floor(unmap_y(ty + 0.5) - y)), 0, height - 1);
        for (int tx = x0; tx <= x1; ++tx) {
            const int col = std::clamp(int(std::floor(unmap_x(tx + 0.5) - x)), 0, width - 1);
            target_[std::size_t(ty) * target_width_ + tx] = data[std::size_t(row) * width + col];
        }
    }
}
Image PrimitiveRenderer::read_target() {
    Image image;
    read_target(image);
    return image;
}
void PrimitiveRenderer::read_target(Image& image) {
    if (!has_output_target()) throw std::runtime_error("No output target");
    flush_target();
    if (gpu_.backend && gpu_.alive() && gpu_.target) { read_gpu_target(*gpu_.backend, gpu_.target, target_width_, target_height_, image); return; }
    static const auto palette = [] {
        std::vector<std::uint32_t> table(32768);
        auto expand = [](unsigned n) { return (n << 3) | (n >> 2); };
        for (unsigned color = 0; color < table.size(); ++color)
            table[color] = 0xff000000u | (expand(color & 31) << 16) | (expand((color >> 5) & 31) << 8) | expand((color >> 10) & 31);
        return table;
    }();
    image.width = target_width_; image.height = target_height_;
    image.pixels.resize(target_.size()); // every element is overwritten below
    auto& pool = RasterPool::instance();
    const unsigned parts = std::min<unsigned>(unsigned(target_height_), pool.size());
    const std::size_t rows = (std::size_t(target_height_) + parts - 1) / parts;
    const std::function<void(unsigned)> job = [&](unsigned index) {
        const std::size_t begin = std::min(target_.size(), index * rows * target_width_);
        const std::size_t end = std::min(target_.size(), (index + 1) * rows * target_width_);
        for (std::size_t i = begin; i < end; ++i) image.pixels[i] = palette[target_[i] & 0x7fff];
    };
    pool.run(parts, job);
}
void PrimitiveRenderer::triangle(Vertex a, Vertex b, Vertex c, unsigned clut, bool textured, bool raw, bool blend,bool dither) {
    // PSX-SPX vertex size restriction, before drawing-area clipping. Quads
    // reach this check as two independent triangles. A large primitive must
    // not become visible merely because a small part intersects the viewport.
    if (std::max({a.x,b.x,c.x})-std::min({a.x,b.x,c.x}) > 1023 ||
        std::max({a.y,b.y,c.y})-std::min({a.y,b.y,c.y}) > 511) return;
    // Apply the signed coordinate wrap to the primitive's common origin,
    // not to separate vertices: a vertex crossing +1023 must not stretch
    // a small triangle across the screen or trigger size rejection.
    int left=std::min({a.x,b.x,c.x}),top=std::min({a.y,b.y,c.y});
    int shift_x=sign11(unsigned(left))-left,shift_y=sign11(unsigned(top))-top;
    for(Vertex* v:{&a,&b,&c}){v->x+=shift_x;v->y+=shift_y;}
    // Affine interpolation, matching the game's original perspective-free
    // texture mapping. No floating point or host-dependent rounding is used.
    auto edge = [](const Vertex& p, const Vertex& q, int x, int y) -> std::int64_t {
        return std::int64_t(q.x-p.x) * (y-p.y) - std::int64_t(q.y-p.y) * (x-p.x);
    };
    auto area = edge(a, b, c.x, c.y);
    if (area == 0) return;
    if (area < 0) { std::swap(b, c); area = -area; }
    auto top_left = [](const Vertex& p, const Vertex& q) { return q.y < p.y || (q.y == p.y && q.x > p.x); };
    int minx = std::max({0, clip_left_, std::min({a.x, b.x, c.x})});
    int maxx = std::min({1023, clip_right_, std::max({a.x, b.x, c.x})});
    int miny = std::max({0, clip_top_, std::min({a.y, b.y, c.y})});
    int maxy = std::min({511, clip_bottom_, std::max({a.y, b.y, c.y})});
    bool ab=top_left(a,b),bc=top_left(b,c),ca=top_left(c,a);
    bool constant_color=(a.r==b.r && a.r==c.r && a.g==b.g && a.g==c.g && a.b==b.b && a.b==c.b) || (textured && raw);
    // Measured UV and RGB ramps require Q12 gradients and a half-unit
    // bias before narrowing, not exact per-pixel barycentric division.
    // Anchor at the leftmost vertex (topmost on ties), independently of
    // packet winding, and keep that origin when the drawing area clips.
    const Vertex* origin=&a;
    for(const Vertex* p:{&b,&c})if(p->x<origin->x || (p->x==origin->x && p->y<origin->y))origin=p;
    struct AttributeGradient {std::int64_t dx,dy,base;};
    auto gradient=[&](int Vertex::* member){
        auto dx=((std::int64_t(b.*member-a.*member)*(c.y-a.y)-std::int64_t(c.*member-a.*member)*(b.y-a.y))*4096)/area;
        auto dy=((std::int64_t(c.*member-a.*member)*(b.x-a.x)-std::int64_t(b.*member-a.*member)*(c.x-a.x))*4096)/area;
        return AttributeGradient{dx,dy,std::int64_t(origin->*member)*4096+2048-origin->x*dx-origin->y*dy};
    };
    const auto ug=textured?gradient(&Vertex::u):AttributeGradient{},vg=textured?gradient(&Vertex::v):AttributeGradient{};
    const auto rg=constant_color?AttributeGradient{}:gradient(&Vertex::r),
        gg=constant_color?AttributeGradient{}:gradient(&Vertex::g),
        bg=constant_color?AttributeGradient{}:gradient(&Vertex::b);
    auto row_a=edge(b,c,minx,miny),row_b=edge(c,a,minx,miny);
    for (int y = miny; y <= maxy; ++y,row_a+=c.x-b.x,row_b+=a.x-c.x) {
      auto wa=row_a,wb=row_b;
      for (int x = minx; x <= maxx; ++x,wa-=c.y-b.y,wb-=a.y-c.y) {
        auto wc=area-wa-wb;
        if (wa < 0 || (wa == 0 && !bc) || wb < 0 || (wb == 0 && !ca) || wc < 0 || (wc == 0 && !ab)) continue;
        auto interp = [&](const AttributeGradient& g) {return int((g.base+x*g.dx+y*g.dy)>>12);};
        auto r = constant_color?a.r:interp(rg), g = constant_color?a.g:interp(gg), blue = constant_color?a.b:interp(bg);
        if (textured) {
            auto color = sample(int((ug.base+x*ug.dx+y*ug.dy)>>12), int((vg.base+x*vg.dx+y*vg.dy)>>12), clut);
            if (color == 0) continue;
            auto shaded=raw?color:std::uint16_t((color&0x8000)|quantize(((color&31)*r)>>4,(((color>>5)&31)*g)>>4,(((color>>10)&31)*blue)>>4,x,y,dither));
            put(x, y, shaded, blend && (color & 0x8000));
        } else put(x, y, quantize(r,g,blue,x,y,dither), blend);
      }
    }
}
void PrimitiveRenderer::shade(int x, int y, int u, int v, int r, int g, int b, unsigned clut, bool textured, bool raw, bool blend, bool dither) {
    if (textured) {
        auto color = sample(u, v, clut);
        if (color == 0) return;
        auto shaded=raw?color:std::uint16_t((color&0x8000)|quantize(((color&31)*r)>>4,(((color>>5)&31)*g)>>4,(((color>>10)&31)*b)>>4,x,y,dither));
        put(x, y, shaded, blend && (color & 0x8000));
    } else put(x, y, quantize(r,g,b,x,y,dither), blend);
}
void PrimitiveRenderer::triangle_precise(const Vertex* iv, const PreciseVertex* pv, unsigned clut, bool textured, bool raw, bool blend, bool dither) {
    // Precise geometry mode (our own method, not derived from any emulator):
    // vertices keep 1/16 pixel precision and are sampled at the same integer
    // pixel positions as the hardware path, with the same top-left fill rule.
    // Edge functions stay exact integers, so triangles sharing a precise edge
    // remain watertight. UVs are perspective correct (interpolated u/z, v/z,
    // 1/z); Gouraud color stays affine like the original GPU.
    constexpr int subpixel = 16;
    struct Point { std::int64_t x, y; };
    Point q[3];
    for (int i = 0; i < 3; ++i) {
        if (!std::isfinite(pv[i].x) || !std::isfinite(pv[i].y)) return;
        q[i] = {std::llround((pv[i].x + offset_x_) * subpixel), std::llround((pv[i].y + offset_y_) * subpixel)};
    }
    auto edge = [](const Point& p, const Point& r, std::int64_t x, std::int64_t y) {
        return (r.x - p.x) * (y - p.y) - (r.y - p.y) * (x - p.x);
    };
    int order[3] = {0, 1, 2};
    auto area = edge(q[0], q[1], q[2].x, q[2].y);
    if (area == 0) return;
    if (area < 0) { std::swap(order[1], order[2]); area = -area; }
    const Point& a = q[order[0]]; const Point& b = q[order[1]]; const Point& c = q[order[2]];
    const Vertex* va = &iv[order[0]]; const Vertex* vb = &iv[order[1]]; const Vertex* vc = &iv[order[2]];
    const PreciseVertex* pa = &pv[order[0]]; const PreciseVertex* pb = &pv[order[1]]; const PreciseVertex* pc = &pv[order[2]];
    auto top_left = [](const Point& p, const Point& r) { return r.y < p.y || (r.y == p.y && r.x > p.x); };
    const bool ab = top_left(a, b), bc = top_left(b, c), ca = top_left(c, a);
    auto floor_div = [](std::int64_t n, std::int64_t d) { auto r = n / d; return r - ((n % d) < 0 ? 1 : 0); };
    int minx = int(std::max<std::int64_t>({0, clip_left_, floor_div(std::min({a.x, b.x, c.x}), subpixel)}));
    int maxx = int(std::min<std::int64_t>({1023, clip_right_, floor_div(std::max({a.x, b.x, c.x}), subpixel) + 1}));
    int miny = int(std::max<std::int64_t>({0, clip_top_, floor_div(std::min({a.y, b.y, c.y}), subpixel)}));
    int maxy = int(std::min<std::int64_t>({511, clip_bottom_, floor_div(std::max({a.y, b.y, c.y}), subpixel) + 1}));
    if (minx > maxx || miny > maxy) return;
    // Perspective weights; fall back to affine if any depth is unusable.
    double w[3] = {pa->inv_z, pb->inv_z, pc->inv_z};
    if (!(w[0] > 0 && w[1] > 0 && w[2] > 0) || !std::isfinite(w[0] + w[1] + w[2])) w[0] = w[1] = w[2] = 1;
    const double uw[3] = {pa->u * w[0], pb->u * w[1], pc->u * w[2]};
    const double vw[3] = {pa->v * w[0], pb->v * w[1], pc->v * w[2]};
    // Clamp to the triangle's own texel range so perspective/rounding error
    // never pulls in a neighbouring texture-page texel at an edge.
    const double umin = std::min({pa->u, pb->u, pc->u}), umax = std::max({pa->u, pb->u, pc->u});
    const double vmin = std::min({pa->v, pb->v, pc->v}), vmax = std::max({pa->v, pb->v, pc->v});
    const int tumin = int(std::floor(umin + 0.5)), tumax = int(std::floor(umax + 0.5));
    const int tvmin = int(std::floor(vmin + 0.5)), tvmax = int(std::floor(vmax + 0.5));
    const bool constant_color = (va->r == vb->r && va->r == vc->r && va->g == vb->g && va->g == vc->g && va->b == vb->b && va->b == vc->b) || (textured && raw);
    const double inv_area = 1.0 / double(area);
    const std::int64_t step_ax = -(c.y - b.y) * subpixel, step_bx = -(a.y - c.y) * subpixel, step_cx = -(b.y - a.y) * subpixel;
    const std::int64_t step_ay = (c.x - b.x) * subpixel, step_by = (a.x - c.x) * subpixel, step_cy = (b.x - a.x) * subpixel;
    std::int64_t row_a = edge(b, c, std::int64_t(minx) * subpixel, std::int64_t(miny) * subpixel);
    std::int64_t row_b = edge(c, a, std::int64_t(minx) * subpixel, std::int64_t(miny) * subpixel);
    std::int64_t row_c = edge(a, b, std::int64_t(minx) * subpixel, std::int64_t(miny) * subpixel);
    for (int y = miny; y <= maxy; ++y, row_a += step_ay, row_b += step_by, row_c += step_cy) {
        auto wa = row_a, wb = row_b, wc = row_c;
        for (int x = minx; x <= maxx; ++x, wa += step_ax, wb += step_bx, wc += step_cx) {
            if (wa < 0 || (wa == 0 && !bc) || wb < 0 || (wb == 0 && !ca) || wc < 0 || (wc == 0 && !ab)) continue;
            const double la = double(wa) * inv_area, lb = double(wb) * inv_area, lc = double(wc) * inv_area;
            int r = va->r, g = va->g, blue = va->b;
            if (!constant_color) {
                r = int(std::floor(la * va->r + lb * vb->r + lc * vc->r + 0.5));
                g = int(std::floor(la * va->g + lb * vb->g + lc * vc->g + 0.5));
                blue = int(std::floor(la * va->b + lb * vb->b + lc * vc->b + 0.5));
            }
            int u = 0, v = 0;
            if (textured) {
                const double iz = la * w[0] + lb * w[1] + lc * w[2];
                const double fu = (la * uw[0] + lb * uw[1] + lc * uw[2]) / iz;
                const double fv = (la * vw[0] + lb * vw[1] + lc * vw[2]) / iz;
                u = std::clamp(int(std::floor(fu + 0.5)), tumin, tumax);
                v = std::clamp(int(std::floor(fv + 0.5)), tvmin, tvmax);
            }
            shade(x, y, u, v, r, g, blue, clut, textured, raw, blend, dither);
        }
    }
}
void PrimitiveRenderer::submit(std::span<const std::uint32_t> words, std::span<const PreciseVertex> precise) {
    if (precise.size() != 3 || words.empty()) { submit(words); return; }
    const auto command = words[0];
    const auto op = command >> 24;
    if (op < 0x20 || op > 0x3f || (op & 8)) { submit(words); return; }
    const bool textured = (op & 4) != 0, blend = (op & 2) != 0, raw = (op & 1) != 0, gouraud = (op & 16) != 0;
    if (words.size() != 4u + (gouraud ? 2u : 0u) + (textured ? 3u : 0u)) { submit(words); return; }
    std::size_t pos = 1;
    Vertex vertices[3];
    unsigned clut = 0, color = command;
    for (int i = 0; i < 3; ++i) {
        if (i && gouraud) color = words[pos++];
        auto xy = words[pos++];
        auto& v = vertices[i];
        v.x = sign11(xy) + offset_x_; v.y = sign11(xy >> 16) + offset_y_;
        v.r = color & 255; v.g = (color >> 8) & 255; v.b = (color >> 16) & 255;
        if (textured) {
            auto uv = words[pos++]; v.u = uv & 255; v.v = (uv >> 8) & 255;
            if (i == 0) clut = uv >> 16;
            if (i == 1) page_ = (page_ & ~0x1ffu) | ((uv >> 16) & 0x1ff);
        }
    }
    // Same visibility rule as the integer path: the hardware size limit is
    // judged on the packet the original would have sent.
    if (std::max({vertices[0].x,vertices[1].x,vertices[2].x})-std::min({vertices[0].x,vertices[1].x,vertices[2].x}) > 1023 ||
        std::max({vertices[0].y,vertices[1].y,vertices[2].y})-std::min({vertices[0].y,vertices[1].y,vertices[2].y}) > polygon_height_limit()) return;
    bool dither=(page_&0x200) && (textured?!raw:gouraud);
    if (!has_output_target() && on_gpu()) { gpu_triangle_precise(vertices, precise.data(), clut, textured, raw, blend, dither); return; }
    if (has_output_target()) {
        double x[3], y[3];
        for (int i = 0; i < 3; ++i) { x[i] = precise[i].x + offset_x_; y[i] = precise[i].y + offset_y_; }
        triangle_target(x, y, vertices, precise.data(), clut, textured, raw, blend, dither);
        return;
    }
    triangle_precise(vertices, precise.data(), clut, textured, raw, blend, dither);
}
void PrimitiveRenderer::submit(std::span<const std::uint32_t> words) {
    if (words.empty()) throw std::runtime_error("Empty primitive");
    const bool gpu = on_gpu();
    std::size_t pos = 0;
    auto next = [&]() { if (pos == words.size()) throw std::runtime_error("Truncated primitive"); return words[pos++]; };
    while (pos < words.size()) {
        auto command = next();
        auto op = command >> 24;
        switch (op) {
        case 0: continue;
        case 0xe1: page_ = command & 0x3fff; continue;
        case 0xe2: window_ = command & 0xfffff; continue;
        case 0xe3: clip_left_ = command & 1023; clip_top_ = (command >> 10) & (has_output_target() ? 1023 : 511); continue;
        case 0xe4: clip_right_ = command & 1023; clip_bottom_ = (command >> 10) & (has_output_target() ? 1023 : 511); continue;
        case 0xe5: offset_x_ = sign11(command); offset_y_ = sign11(command >> 11); continue;
        case 0xe6: force_mask_ = (command & 1) != 0; check_mask_ = (command & 2) != 0; continue;
        }
        bool textured = (op & 4) != 0, blend = (op & 2) != 0, raw = (op & 1) != 0;
        if (op == 0x40 || op == 0x42) {
            auto a=next(), b=next();
            int x=sign11(a)+offset_x_, y=sign11(a>>16)+offset_y_;
            int end_x=sign11(b)+offset_x_, end_y=sign11(b>>16)+offset_y_;
            int dx=std::abs(end_x-x), dy=-std::abs(end_y-y);
            if(dx>1023 || -dy>polygon_height_limit())continue;
            int left=std::min(x,end_x),top=std::min(y,end_y);
            int shift_x=sign11(unsigned(left))-left,shift_y=sign11(unsigned(top))-top;
            x+=shift_x;end_x+=shift_x;y+=shift_y;end_y+=shift_y;
            if(has_output_target()){line_target(x,y,end_x,end_y,command,blend);continue;}
            // Hardware octant captures (psx.wiki, gpuraster_safe/03LIN):
            // reverse endpoints preserve coverage. X half-pixels round down;
            // Y ties follow the slope after ordering endpoints left-to-right.
            // Keep the full segment while clipping so its phase cannot shift.
            if(x>end_x){std::swap(x,end_x);std::swap(y,end_y);}
            const int steps=std::max(dx,-dy);
            if(gpu){
                GpuCommand line;
                line.set_int(GpuCommand::X0,std::max({0,clip_left_,x}));line.set_int(GpuCommand::X1,std::min({1023,clip_right_,end_x}));
                line.set_int(GpuCommand::Y0,std::max({0,clip_top_,std::min(y,end_y)}));line.set_int(GpuCommand::Y1,std::min({511,clip_bottom_,std::max(y,end_y)}));
                line.w[GpuCommand::Flags]=GpuCommand::LineVram|(blend?GpuCommand::Blend:0u)|((page_&0x200)?GpuCommand::Dither:0u);
                line.w[GpuCommand::Page]=page_;line.w[GpuCommand::Color]=command;
                line.set_int(GpuCommand::Data,x);line.set_int(GpuCommand::Data+1,y);line.set_int(GpuCommand::Data+2,end_x);
                line.set_int(GpuCommand::Data+3,end_y);line.set_int(GpuCommand::Data+4,steps);
                queue_vram(line,false,0);
                continue;
            }
            auto floor_div=[](int n,int d){int q=n/d;return q-(n%d<0);};
            for(int i=0;i<=steps;++i){
                int px=x,py=y;
                if(steps){
                    px=floor_div(2*(x*steps+(end_x-x)*i)+steps-1,2*steps);
                    py=floor_div(2*(y*steps+(end_y-y)*i)+steps-(end_y<y?1:0),2*steps);
                }
                put(px,py,quantize(command&255,(command>>8)&255,(command>>16)&255,px,py,(page_&0x200)!=0),blend);
            }
            continue;
        }
        if (op >= 0x60 && op <= 0x7f) {
            auto xy = next();
            // Rectangle origins wrap to signed 11 bits after adding the
            // drawing offset. Extents do not wrap at the VRAM boundary.
            int x = sign11(unsigned(sign11(xy) + offset_x_));
            int y = sign11(unsigned(sign11(xy >> 16) + offset_y_));
            unsigned uv = textured ? next() : 0;
            unsigned clut = uv >> 16;
            int u = uv & 255, v = (uv >> 8) & 255, width, height;
            switch ((op >> 3) & 3) {
            case 0: { auto wh = next(); width = wh & 1023; height = (wh >> 16) & 511; break; }
            case 1: width = height = 1; break;
            case 2: width = height = 8; break;
            default: width = height = 16; break;
            }
            int r = command & 255, g = (command >> 8) & 255, b = (command >> 16) & 255;
            if (has_output_target()) { rectangle_target(x, y, width, height, u, v, clut, r, g, b, textured, raw, blend); continue; }
            if (gpu) {
                if (width <= 0 || height <= 0) continue;
                if (textured && ((page_ >> 7) & 3) == 3) throw std::runtime_error("Reserved texture depth");
                GpuCommand rect;
                rect.set_int(GpuCommand::X0, std::max({0, clip_left_, x})); rect.set_int(GpuCommand::X1, std::min({1023, clip_right_, x + width - 1}));
                rect.set_int(GpuCommand::Y0, std::max({0, clip_top_, y})); rect.set_int(GpuCommand::Y1, std::min({511, clip_bottom_, y + height - 1}));
                rect.w[GpuCommand::Flags] = GpuCommand::Rectangle | (textured ? GpuCommand::Textured : 0u) | (raw ? GpuCommand::Raw : 0u) | (blend ? GpuCommand::Blend : 0u);
                rect.w[GpuCommand::Page] = page_; rect.w[GpuCommand::Window] = window_; rect.w[GpuCommand::Clut] = clut;
                rect.set_int(GpuCommand::R, r); rect.set_int(GpuCommand::G, g); rect.set_int(GpuCommand::B, b);
                rect.set_int(GpuCommand::A0, u); rect.set_int(GpuCommand::A1, v); rect.set_int(GpuCommand::A2, width); rect.set_int(GpuCommand::A3, height);
                // col = x - rect x exactly: (X - x0) * 1 + (x0 - x) + 0.5, floored.
                rect.set_float(GpuCommand::Data, 1.0f); rect.set_float(GpuCommand::Data + 1, float(rect.x0() - x) + 0.5f);
                rect.set_float(GpuCommand::Data + 2, 1.0f); rect.set_float(GpuCommand::Data + 3, float(rect.y0() - y) + 0.5f);
                queue_vram(rect, textured, clut);
                continue;
            }
            for (int row = 0; row < height; ++row) for (int col = 0; col < width; ++col) {
                auto color = textured ? sample(u + ((page_ & 0x1000) ? -col : col), v + ((page_ & 0x2000) ? -row : row), clut) : rgb(r >> 3, g >> 3, b >> 3);
                if (textured && color == 0) continue;
                bool semi = blend && (!textured || (color & 0x8000));
                if (textured && !raw) color = modulate(color, r, g, b);
                put(x + col, y + row, color, semi);
            }
            continue;
        }
        if (op >= 0x20 && op <= 0x3f) {
            bool gouraud = (op & 16) != 0;
            int count = (op & 8) ? 4 : 3;
            std::array<Vertex, 4> vertices;
            unsigned clut = 0, color = command;
            for (int i = 0; i < count; ++i) {
                if (i && gouraud) color = next();
                auto xy = next();
                auto& v = vertices[i];
                v.x = sign11(xy) + offset_x_; v.y = sign11(xy >> 16) + offset_y_;
                v.r = color & 255; v.g = (color >> 8) & 255; v.b = (color >> 16) & 255;
                if (textured) {
                    auto uv = next(); v.u = uv & 255; v.v = (uv >> 8) & 255;
                    if (i == 0) clut = uv >> 16;
                    if (i == 1) page_ = (page_ & ~0x1ffu) | ((uv >> 16) & 0x1ff);
                }
            }
            bool dither=(page_&0x200) && (textured?!raw:gouraud);
            if (has_output_target()) {
                auto draw = [&](int i0, int i1, int i2) {
                    Vertex tri[3] = {vertices[i0], vertices[i1], vertices[i2]};
                    // Same size rejection and signed-origin wrap as triangle().
                    if (std::max({tri[0].x,tri[1].x,tri[2].x})-std::min({tri[0].x,tri[1].x,tri[2].x}) > 1023 ||
                        std::max({tri[0].y,tri[1].y,tri[2].y})-std::min({tri[0].y,tri[1].y,tri[2].y}) > polygon_height_limit()) return;
                    int left=std::min({tri[0].x,tri[1].x,tri[2].x}),top=std::min({tri[0].y,tri[1].y,tri[2].y});
                    int shift_x=sign11(unsigned(left))-left,shift_y=sign11(unsigned(top))-top;
                    double x[3], y[3];
                    for (int i = 0; i < 3; ++i) { x[i] = tri[i].x + shift_x; y[i] = tri[i].y + shift_y; }
                    triangle_target(x, y, tri, nullptr, clut, textured, raw, blend, dither);
                };
                draw(0, 1, 2);
                if (count == 4) draw(1, 3, 2);
                continue;
            }
            if (gpu) {
                gpu_triangle(vertices[0], vertices[1], vertices[2], clut, textured, raw, blend, dither);
                if (count == 4) gpu_triangle(vertices[1], vertices[3], vertices[2], clut, textured, raw, blend, dither);
                continue;
            }
            triangle(vertices[0], vertices[1], vertices[2], clut, textured, raw, blend,dither);
            if (count == 4) triangle(vertices[1], vertices[3], vertices[2], clut, textured, raw, blend,dither);
            continue;
        }
        throw std::runtime_error("Unsupported native draw packet: " + std::to_string(op));
    }
}
Image PrimitiveRenderer::read_display(int x, int y, int width, int height) const {
    if (width <= 0 || height <= 0 || width > 1024 || height > 512) throw std::runtime_error("Invalid display rectangle");
    sync_vram();
    Image image{width, height, std::vector<std::uint32_t>(std::size_t(width) * height)};
    auto expand = [](unsigned n) { return (n << 3) | (n >> 2); };
    for (int row = 0; row < height; ++row) for (int col = 0; col < width; ++col) {
        auto color = pixel(x + col, y + row);
        image.pixels[std::size_t(row) * width + col] = 0xff000000u | (expand(color & 31) << 16) | (expand((color >> 5) & 31) << 8) | expand((color >> 10) & 31);
    }
    return image;
}
void PrimitiveRenderer::upload_rgb24(int word_x, int y, const Image& image) {
    if (image.width <= 0 || image.height <= 0 || image.width*3 > 2048 || image.height > 512 || image.pixels.size() != std::size_t(image.width)*image.height)
        throw std::runtime_error("Invalid RGB24 upload");
    if (on_gpu()) {
        flush_gpu();
        // Whole 16-bit words (an even byte count) overwrite VRAM without
        // reading it; otherwise merge into an up-to-date CPU copy first.
        const bool whole_words = (image.width * 3) % 2 == 0;
        if (!whole_words) sync_vram();
        for (int row = 0; row < image.height; ++row) for (int x = 0; x < image.width; ++x) {
            auto color = image.pixels[std::size_t(row)*image.width+x];
            for (int component = 0; component < 3; ++component) {
                int byte = (word_x*2 + x*3 + component) & 2047;
                auto& dst = pixels_[std::size_t((y+row)&511)*1024 + byte/2];
                int shift = (byte&1)*8;
                unsigned value = (color >> (16-component*8)) & 255;
                dst = static_cast<std::uint16_t>((dst & ~(255 << shift)) | (value << shift));
            }
        }
        const int words = (image.width * 3 + 1) / 2 + (whole_words ? 0 : 1);
        std::vector<std::uint16_t> block(std::size_t(words) * image.height);
        for (int row = 0; row < image.height; ++row) for (int i = 0; i < words; ++i)
            block[std::size_t(row) * words + i] = pixels_[std::size_t((y + row) & 511) * 1024 + ((word_x + i) & 1023)];
        gpu_.backend->write(gpu_.vram, word_x & 1023, y & 511, words, image.height, block.data());
        return;
    }
    for (int row = 0; row < image.height; ++row) for (int x = 0; x < image.width; ++x) {
        auto color = image.pixels[std::size_t(row)*image.width+x];
        for (int component = 0; component < 3; ++component) {
            int byte = (word_x*2 + x*3 + component) & 2047;
            auto& dst = pixels_[std::size_t((y+row)&511)*1024 + byte/2];
            int shift = (byte&1)*8;
            unsigned value = (color >> (16-component*8)) & 255;
            dst = static_cast<std::uint16_t>((dst & ~(255 << shift)) | (value << shift));
        }
    }
}
Image PrimitiveRenderer::read_display24(int word_x, int y, int width, int height) const {
    if (width <= 0 || height <= 0 || width*3 > 2048 || height > 512) throw std::runtime_error("Invalid RGB24 display");
    sync_vram();
    Image image{width,height,std::vector<std::uint32_t>(std::size_t(width)*height)};
    for (int row = 0; row < height; ++row) for (int x = 0; x < width; ++x) {
        unsigned color = 0xff000000u;
        for (int component = 0; component < 3; ++component) {
            int byte = (word_x*2 + x*3 + component) & 2047;
            unsigned value = (pixel(byte/2,y+row) >> ((byte&1)*8)) & 255;
            color |= value << (16-component*8);
        }
        image.pixels[std::size_t(row)*width+x] = color;
    }
    return image;
}
}
