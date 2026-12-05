// GPU execution of PrimitiveRenderer (see gpu_backend.hpp). The packet
// decoding, clipping, size limits, coordinate wrap and primitive setup stay
// the software rasterizer's own (gpu.cpp); this file turns the set-up
// primitives into shader commands and keeps the CPU copy of VRAM in step.
#include "gpu.hpp"
#include "frame_profile.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <execution>
#include <stdexcept>

namespace turismo {
namespace {
std::atomic<GpuBackend*> current_backend{nullptr};
std::atomic<unsigned> backend_epoch{1};
std::atomic<bool> raster_enabled{true};
int sign11(unsigned value) { return static_cast<int>((value & 2047) ^ 1024) - 1024; }
bool overlaps(const GpuRect& a, const GpuRect& b) { return !a.empty() && !b.empty() && a.x0 <= b.x1 && b.x0 <= a.x1 && a.y0 <= b.y1 && b.y0 <= a.y1; }
GpuRect unite(const GpuRect& a, const GpuRect& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    return {std::min(a.x0, b.x0), std::min(a.y0, b.y0), std::max(a.x1, b.x1), std::max(a.y1, b.y1)};
}
// Keeps a short list of rectangles; beyond it everything merges into one.
void remember(std::vector<GpuRect>& list, const GpuRect& r) {
    if (r.empty()) return;
    if (list.size() < 16) { list.push_back(r); return; }
    GpuRect all = r;
    for (const auto& item : list) all = unite(all, item);
    list.assign(1, all);
}
bool any_overlap(const std::vector<GpuRect>& list, const GpuRect& r) {
    for (const auto& item : list) if (overlaps(item, r)) return true;
    return false;
}
// VRAM areas a textured primitive can read: its texture page (as wide as
// the colour depth needs) and its CLUT row. Horizontal wrap splits a rect.
void footprint(unsigned page, unsigned clut, std::vector<GpuRect>& out) {
    const int base_x = int(page & 15) * 64, base_y = int(page & 16) * 16, depth = int((page >> 7) & 3);
    const int width = depth == 0 ? 64 : depth == 1 ? 128 : 256;
    auto add = [&](int x, int y, int w, int h) {
        if (x + w <= 1024) out.push_back({x, y, x + w - 1, y + h - 1});
        else { out.push_back({x, y, 1023, y + h - 1}); out.push_back({0, y, x + w - 1025, y + h - 1}); }
    };
    add(base_x, base_y, width, 256);
    if (depth < 2) add(int(clut & 63) * 16, int((clut >> 6) & 511), depth == 0 ? 16 : 256, 1);
}
// Edge functions E = C + A*X + B*Y for the edges (b,c), (c,a), (a,b) of a
// counter-clockwise triangle in fixed point (s units per pixel), sampled at
// X*s + h. Coverage is E >= 0 on an inclusive edge and E >= 1 otherwise,
// the software rasterizer's integer edge test.
void set_edges(GpuCommand& c, const std::int64_t* px, const std::int64_t* py, std::int64_t s, std::int64_t h) {
    const int ends[3][2] = {{1, 2}, {2, 0}, {0, 1}};
    for (int i = 0; i < 3; ++i) {
        const auto ax = px[ends[i][0]], ay = py[ends[i][0]], bx = px[ends[i][1]], by = py[ends[i][1]];
        c.set_int64(GpuCommand::Edges + 2 * i, (bx - ax) * (h - ay) - (by - ay) * (h - ax));
        c.set_int64(GpuCommand::Edges + 6 + 2 * i, -(by - ay) * s);
        c.set_int64(GpuCommand::Edges + 12 + 2 * i, (bx - ax) * s);
    }
}
// Attribute plane value = base + (X - x0)*dx + (Y - y0)*dy.
void set_plane(GpuCommand& c, int index, double dx, double dy, double base) {
    c.set_float(GpuCommand::Data + index * 3, float(dx));
    c.set_float(GpuCommand::Data + index * 3 + 1, float(dy));
    c.set_float(GpuCommand::Data + index * 3 + 2, float(base));
}
void set_bounds(GpuCommand& c, int x0, int y0, int x1, int y1) {
    c.set_int(GpuCommand::X0, x0); c.set_int(GpuCommand::Y0, y0); c.set_int(GpuCommand::X1, x1); c.set_int(GpuCommand::Y1, y1);
}
std::uint32_t state_flags(unsigned kind, bool force_mask, bool check_mask) {
    return kind | (force_mask ? GpuCommand::ForceMask : 0u) | (check_mask ? GpuCommand::CheckMask : 0u);
}
// Target command (gpu.cpp triangle_target/rectangle_target/line_target).
GpuCommand convert(const PrimitiveRenderer::TargetCommand& t) {
    using Kind = PrimitiveRenderer::TargetCommand::Kind;
    GpuCommand c;
    set_bounds(c, t.x0, t.y0, t.x1, t.y1);
    c.w[GpuCommand::Page] = t.page; c.w[GpuCommand::Window] = t.window; c.w[GpuCommand::Clut] = t.clut;
    c.set_int(GpuCommand::R, t.r); c.set_int(GpuCommand::G, t.g); c.set_int(GpuCommand::B, t.b);
    std::uint32_t flags = (t.force_mask ? GpuCommand::ForceMask : 0u) | (t.check_mask ? GpuCommand::CheckMask : 0u) |
        (t.blend ? GpuCommand::Blend : 0u) | (t.dither ? GpuCommand::Dither : 0u);
    switch (t.kind) {
    case Kind::Triangle: {
        flags |= GpuCommand::TriangleFloat | (t.textured ? GpuCommand::Textured : 0u) | (t.raw ? GpuCommand::Raw : 0u) |
            (t.constant_color ? GpuCommand::Constant : 0u) | (t.perspective ? GpuCommand::Perspective : 0u) |
            (t.bc ? GpuCommand::InclusiveBc : 0u) | (t.ca ? GpuCommand::InclusiveCa : 0u) | (t.ab ? GpuCommand::InclusiveAb : 0u);
        set_edges(c, t.px, t.py, 256, 128);
        // gpu.cpp evaluates planes at (x + sample_x, y + sample_y).
        const double fx = t.x0 + t.sample_x, fy = t.y0 + t.sample_y;
        for (int i = 0; i < 6; ++i) set_plane(c, i, t.plane[i][0], t.plane[i][1], t.plane[i][2] + fx * t.plane[i][0] + fy * t.plane[i][1]);
        c.set_int(GpuCommand::A0, t.umin); c.set_int(GpuCommand::A1, t.umax); c.set_int(GpuCommand::A2, t.vmin); c.set_int(GpuCommand::A3, t.vmax);
        break;
    }
    case Kind::Rectangle:
        flags |= GpuCommand::Rectangle | (t.textured ? GpuCommand::Textured : 0u) | (t.raw ? GpuCommand::Raw : 0u);
        c.set_int(GpuCommand::A0, t.u); c.set_int(GpuCommand::A1, t.v); c.set_int(GpuCommand::A2, t.width); c.set_int(GpuCommand::A3, t.height);
        // col = floor((x + 0.5) * scale + offset), relative to x0 for precision.
        c.set_float(GpuCommand::Data, float(t.col_scale));
        c.set_float(GpuCommand::Data + 1, float((t.x0 + 0.5) * t.col_scale + t.col_offset));
        c.set_float(GpuCommand::Data + 2, float(t.row_scale));
        c.set_float(GpuCommand::Data + 3, float((t.y0 + 0.5) * t.row_scale + t.row_offset));
        break;
    case Kind::Line:
        flags |= GpuCommand::LineTarget;
        c.w[GpuCommand::Color] = t.color;
        c.set_float(GpuCommand::Data, float(t.lx0)); c.set_float(GpuCommand::Data + 1, float(t.ly0));
        c.set_float(GpuCommand::Data + 2, float(t.lx1)); c.set_float(GpuCommand::Data + 3, float(t.ly1));
        c.set_int(GpuCommand::Data + 4, t.thickness);
        c.set_int(GpuCommand::Data + 5, std::max(1, int(std::ceil(std::max(std::abs(t.lx1 - t.lx0), std::abs(t.ly1 - t.ly0))))));
        break;
    }
    c.w[GpuCommand::Flags] = flags;
    return c;
}
std::vector<std::uint32_t> palette_table() {
    std::vector<std::uint32_t> table(32768);
    auto expand = [](unsigned n) { return (n << 3) | (n >> 2); };
    for (unsigned color = 0; color < table.size(); ++color)
        table[color] = 0xff000000u | (expand(color & 31) << 16) | (expand((color >> 5) & 31) << 8) | expand((color >> 10) & 31);
    return table;
}
}

void GpuCommand::set_float(std::size_t i, float v) { std::memcpy(&w[i], &v, 4); }

GpuBackend* gpu_backend() noexcept { return current_backend.load(); }
void set_gpu_backend(GpuBackend* backend) noexcept {
    if (current_backend.exchange(backend) != backend) ++backend_epoch;
}
unsigned gpu_backend_epoch() noexcept { return backend_epoch.load(); }
bool gpu_raster_enabled() noexcept { return raster_enabled.load(); }
void set_gpu_raster_enabled(bool enabled) noexcept { raster_enabled.store(enabled); }

bool GpuSurfaces::alive() const noexcept { return backend && epoch == gpu_backend_epoch() && backend == gpu_backend(); }
void GpuSurfaces::release() noexcept {
    if (alive()) {
        if (vram) backend->destroy_surface(vram);
        if (target) backend->destroy_surface(target);
    }
    backend = nullptr; vram = target = 0; target_width = target_height = 0; vram_stale = false;
}
GpuSurfaces::GpuSurfaces(const GpuSurfaces& other) { *this = other; }
GpuSurfaces::GpuSurfaces(GpuSurfaces&& other) noexcept { *this = std::move(other); }
GpuSurfaces& GpuSurfaces::operator=(const GpuSurfaces& other) {
    if (this == &other) return *this;
    release();
    if (!other.alive()) return *this;
    backend = other.backend; epoch = other.epoch; vram_stale = other.vram_stale;
    if (other.vram) { vram = backend->create_surface(1024, 512); backend->copy_surface(other.vram, vram); }
    if (other.target) {
        target = backend->create_surface(other.target_width, other.target_height);
        backend->copy_surface(other.target, target);
        target_width = other.target_width; target_height = other.target_height;
    }
    return *this;
}
GpuSurfaces& GpuSurfaces::operator=(GpuSurfaces&& other) noexcept {
    if (this == &other) return *this;
    release();
    backend = other.backend; epoch = other.epoch; vram = other.vram; target = other.target;
    target_width = other.target_width; target_height = other.target_height; vram_stale = other.vram_stale;
    other.backend = nullptr; other.vram = other.target = 0; other.vram_stale = false;
    return *this;
}

bool PrimitiveRenderer::on_gpu() {
    if (worker_) return false;
    GpuBackend* active = gpu_raster_enabled() ? gpu_backend() : nullptr;
    if (gpu_.backend && (!gpu_.alive() || gpu_.backend != active)) detach_gpu();
    if (!active) return false;
    if (!gpu_.backend) attach_gpu(active);
    return true;
}
void PrimitiveRenderer::attach_gpu(GpuBackend* backend) {
    flush_cpu_target(); // software-queued target draws land in target_ first
    gpu_.release();
    gpu_.backend = backend; gpu_.epoch = gpu_backend_epoch();
    gpu_.vram = backend->create_surface(1024, 512);
    backend->write(gpu_.vram, 0, 0, 1024, 512, pixels_.data());
    gpu_.vram_stale = false;
    if (has_output_target()) {
        gpu_.target = backend->create_surface(target_width_, target_height_);
        gpu_.target_width = target_width_; gpu_.target_height = target_height_;
        if (target_.size() == std::size_t(target_width_) * target_height_)
            backend->write(gpu_.target, 0, 0, target_width_, target_height_, target_.data());
        target_.clear(); target_.shrink_to_fit();
    }
    gpu_pending_.clear(); gpu_written_.clear(); gpu_sampled_.clear(); gpu_region_ = {};
}
void PrimitiveRenderer::detach_gpu() {
    if (gpu_.alive()) {
        flush_gpu();
        if (gpu_.vram_stale) gpu_.backend->read(gpu_.vram, 0, 0, 1024, 512, pixels_.data());
        if (has_output_target()) {
            target_.assign(std::size_t(target_width_) * target_height_, 0);
            if (gpu_.target && gpu_.target_width == target_width_ && gpu_.target_height == target_height_)
                gpu_.backend->read(gpu_.target, 0, 0, target_width_, target_height_, target_.data());
        }
    } else if (has_output_target()) target_.assign(std::size_t(target_width_) * target_height_, 0);
    gpu_.release();
    gpu_pending_.clear(); gpu_written_.clear(); gpu_sampled_.clear(); gpu_region_ = {};
}
void PrimitiveRenderer::sync_vram() const {
    if (!gpu_.backend || !gpu_.vram_stale) return;
    if (gpu_.alive()) {
        auto& self = const_cast<PrimitiveRenderer&>(*this);
        self.flush_gpu();
        gpu_.backend->read(gpu_.vram, 0, 0, 1024, 512, self.pixels_.data());
    }
    gpu_.vram_stale = false;
}
void PrimitiveRenderer::flush_gpu() {
    if (!gpu_.alive()) { pending_.clear(); gpu_pending_.clear(); return; }
    if (!pending_.empty()) {
        if (gpu_.target) {
            ProfileScope scope(ProfileSection::FlushConvert);
            // Independent per command: convert in parallel chunks.
            gpu_converted_.resize(pending_.size());
            constexpr std::size_t chunk = 512;
            const std::size_t chunks = (pending_.size() + chunk - 1) / chunk;
            std::vector<GpuRect> regions(chunks);
            std::vector<std::size_t> order(chunks);
            for (std::size_t k = 0; k < chunks; ++k) order[k] = k;
            auto convert_chunk = [&](std::size_t k) {
                GpuRect r;
                for (std::size_t i = k * chunk, end = std::min(pending_.size(), i + chunk); i < end; ++i) {
                    const auto& command = pending_[i];
                    gpu_converted_[i] = convert(command);
                    r = unite(r, {command.x0, command.y0, command.x1, command.y1});
                }
                regions[k] = r;
            };
            if (chunks > 1 && parallel_draw()) std::for_each(std::execution::par, order.begin(), order.end(), convert_chunk);
            else for (auto k : order) convert_chunk(k);
            GpuRect region;
            for (const auto& r : regions) region = unite(region, r);
            gpu_.backend->draw(gpu_.target, gpu_.vram, gpu_converted_, region);
        }
        pending_.clear();
    }
    if (!gpu_pending_.empty()) {
        gpu_.backend->draw(gpu_.vram, gpu_.vram, gpu_pending_, gpu_region_);
        gpu_.vram_stale = true;
        gpu_pending_.clear();
    }
    gpu_written_.clear(); gpu_sampled_.clear(); gpu_region_ = {};
}
void PrimitiveRenderer::queue_vram(GpuCommand& c, bool textured, unsigned clut) {
    const GpuRect written{c.x0(), c.y0(), c.x1(), c.y1()};
    if (written.empty()) return;
    std::vector<GpuRect> reads;
    if (textured) footprint(page_, clut, reads);
    bool hazard = any_overlap(gpu_sampled_, written);
    for (const auto& r : reads) hazard = hazard || any_overlap(gpu_written_, r);
    if (hazard) flush_gpu();
    c.w[GpuCommand::Flags] |= (force_mask_ ? GpuCommand::ForceMask : 0u) | (check_mask_ ? GpuCommand::CheckMask : 0u);
    gpu_pending_.push_back(c);
    remember(gpu_written_, written);
    for (const auto& r : reads) remember(gpu_sampled_, r);
    gpu_region_ = unite(gpu_region_, written);
    gpu_.vram_stale = true;
}
// gpu.cpp triangle(): integer vertices, Q12 attribute gradients.
void PrimitiveRenderer::gpu_triangle(Vertex a, Vertex b, Vertex c, unsigned clut, bool textured, bool raw, bool blend, bool dither) {
    if (std::max({a.x,b.x,c.x})-std::min({a.x,b.x,c.x}) > 1023 || std::max({a.y,b.y,c.y})-std::min({a.y,b.y,c.y}) > 511) return;
    int left=std::min({a.x,b.x,c.x}),top=std::min({a.y,b.y,c.y});
    int shift_x=sign11(unsigned(left))-left,shift_y=sign11(unsigned(top))-top;
    for(Vertex* v:{&a,&b,&c}){v->x+=shift_x;v->y+=shift_y;}
    auto edge = [](const Vertex& p, const Vertex& q, int x, int y) -> std::int64_t {
        return std::int64_t(q.x-p.x) * (y-p.y) - std::int64_t(q.y-p.y) * (x-p.x);
    };
    auto area = edge(a, b, c.x, c.y);
    if (area == 0) return;
    if (area < 0) { std::swap(b, c); area = -area; }
    if (textured && ((page_ >> 7) & 3) == 3) throw std::runtime_error("Reserved texture depth");
    auto top_left = [](const Vertex& p, const Vertex& q) { return q.y < p.y || (q.y == p.y && q.x > p.x); };
    int minx = std::max({0, clip_left_, std::min({a.x, b.x, c.x})});
    int maxx = std::min({1023, clip_right_, std::max({a.x, b.x, c.x})});
    int miny = std::max({0, clip_top_, std::min({a.y, b.y, c.y})});
    int maxy = std::min({511, clip_bottom_, std::max({a.y, b.y, c.y})});
    if (minx > maxx || miny > maxy) return;
    const bool ab=top_left(a,b),bc=top_left(b,c),ca=top_left(c,a);
    const bool constant=(a.r==b.r && a.r==c.r && a.g==b.g && a.g==c.g && a.b==b.b && a.b==c.b) || (textured && raw);
    const Vertex* origin=&a;
    for(const Vertex* p:{&b,&c})if(p->x<origin->x || (p->x==origin->x && p->y<origin->y))origin=p;
    GpuCommand cmd;
    set_bounds(cmd, minx, miny, maxx, maxy);
    int slot = 0;
    auto gradient=[&](int Vertex::* member){
        auto dx=((std::int64_t(b.*member-a.*member)*(c.y-a.y)-std::int64_t(c.*member-a.*member)*(b.y-a.y))*4096)/area;
        auto dy=((std::int64_t(c.*member-a.*member)*(b.x-a.x)-std::int64_t(b.*member-a.*member)*(c.x-a.x))*4096)/area;
        const std::size_t at = GpuCommand::Data + std::size_t(slot) * 6;
        cmd.set_int64(at, dx); cmd.set_int64(at + 2, dy);
        cmd.set_int64(at + 4, std::int64_t(origin->*member)*4096+2048-origin->x*dx-origin->y*dy);
    };
    if (!constant) { slot = 0; gradient(&Vertex::r); slot = 1; gradient(&Vertex::g); slot = 2; gradient(&Vertex::b); }
    if (textured) { slot = 3; gradient(&Vertex::u); slot = 4; gradient(&Vertex::v); }
    const std::int64_t px[3] = {a.x, b.x, c.x}, py[3] = {a.y, b.y, c.y};
    set_edges(cmd, px, py, 1, 0);
    cmd.w[GpuCommand::Flags] = GpuCommand::TriangleQ12 | (textured ? GpuCommand::Textured : 0u) | (raw ? GpuCommand::Raw : 0u) |
        (blend ? GpuCommand::Blend : 0u) | (dither ? GpuCommand::Dither : 0u) | (constant ? GpuCommand::Constant : 0u) |
        (bc ? GpuCommand::InclusiveBc : 0u) | (ca ? GpuCommand::InclusiveCa : 0u) | (ab ? GpuCommand::InclusiveAb : 0u);
    cmd.w[GpuCommand::Page] = page_; cmd.w[GpuCommand::Window] = window_; cmd.w[GpuCommand::Clut] = clut;
    cmd.set_int(GpuCommand::R, a.r); cmd.set_int(GpuCommand::G, a.g); cmd.set_int(GpuCommand::B, a.b);
    queue_vram(cmd, textured, clut);
}
// gpu.cpp triangle_precise(): 1/16 pixel vertices, barycentric attributes
// (a plane over pixel coordinates), perspective-correct UVs.
void PrimitiveRenderer::gpu_triangle_precise(const Vertex* iv, const PreciseVertex* pv, unsigned clut, bool textured, bool raw, bool blend, bool dither) {
    constexpr int subpixel = 16;
    std::int64_t qx[3], qy[3];
    for (int i = 0; i < 3; ++i) {
        if (!std::isfinite(pv[i].x) || !std::isfinite(pv[i].y)) return;
        qx[i] = std::llround((pv[i].x + offset_x_) * subpixel); qy[i] = std::llround((pv[i].y + offset_y_) * subpixel);
    }
    int order[3] = {0, 1, 2};
    auto area = (qx[1] - qx[0]) * (qy[2] - qy[0]) - (qy[1] - qy[0]) * (qx[2] - qx[0]);
    if (area == 0) return;
    if (area < 0) std::swap(order[1], order[2]);
    if (textured && ((page_ >> 7) & 3) == 3) throw std::runtime_error("Reserved texture depth");
    std::int64_t px[3], py[3];
    for (int i = 0; i < 3; ++i) { px[i] = qx[order[i]]; py[i] = qy[order[i]]; }
    auto top_left = [&](int p, int r) { return py[r] < py[p] || (py[r] == py[p] && px[r] > px[p]); };
    const bool ab = top_left(0, 1), bc = top_left(1, 2), ca = top_left(2, 0);
    auto floor_div = [](std::int64_t n, std::int64_t d) { auto r = n / d; return r - ((n % d) < 0 ? 1 : 0); };
    int minx = int(std::max<std::int64_t>({0, clip_left_, floor_div(std::min({px[0], px[1], px[2]}), subpixel)}));
    int maxx = int(std::min<std::int64_t>({1023, clip_right_, floor_div(std::max({px[0], px[1], px[2]}), subpixel) + 1}));
    int miny = int(std::max<std::int64_t>({0, clip_top_, floor_div(std::min({py[0], py[1], py[2]}), subpixel)}));
    int maxy = int(std::min<std::int64_t>({511, clip_bottom_, floor_div(std::max({py[0], py[1], py[2]}), subpixel) + 1}));
    if (minx > maxx || miny > maxy) return;
    const Vertex* v[3] = {&iv[order[0]], &iv[order[1]], &iv[order[2]]};
    const PreciseVertex* p[3] = {&pv[order[0]], &pv[order[1]], &pv[order[2]]};
    GpuCommand cmd;
    set_bounds(cmd, minx, miny, maxx, maxy);
    set_edges(cmd, px, py, subpixel, 0);
    // Barycentric interpolation equals the plane through the three
    // (rounded) vertices, over whole-pixel coordinates.
    double X[3], Y[3];
    for (int i = 0; i < 3; ++i) { X[i] = double(px[i]) / subpixel; Y[i] = double(py[i]) / subpixel; }
    const double det = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0]);
    auto plane = [&](int index, double a0, double a1, double a2) {
        const double dx = ((a1 - a0) * (Y[2] - Y[0]) - (a2 - a0) * (Y[1] - Y[0])) / det;
        const double dy = ((a2 - a0) * (X[1] - X[0]) - (a1 - a0) * (X[2] - X[0])) / det;
        set_plane(cmd, index, dx, dy, a0 + (minx - X[0]) * dx + (miny - Y[0]) * dy);
    };
    const bool constant = (v[0]->r == v[1]->r && v[0]->r == v[2]->r && v[0]->g == v[1]->g && v[0]->g == v[2]->g &&
                           v[0]->b == v[1]->b && v[0]->b == v[2]->b) || (textured && raw);
    if (!constant) {
        plane(0, v[0]->r, v[1]->r, v[2]->r); plane(1, v[0]->g, v[1]->g, v[2]->g); plane(2, v[0]->b, v[1]->b, v[2]->b);
    }
    bool perspective = false;
    if (textured) {
        double w[3] = {p[0]->inv_z, p[1]->inv_z, p[2]->inv_z};
        perspective = w[0] > 0 && w[1] > 0 && w[2] > 0 && std::isfinite(w[0] + w[1] + w[2]);
        if (!perspective) w[0] = w[1] = w[2] = 1;
        else { const double scale = 3.0 / (w[0] + w[1] + w[2]); for (auto& value : w) value *= scale; }
        plane(3, p[0]->u * w[0], p[1]->u * w[1], p[2]->u * w[2]);
        plane(4, p[0]->v * w[0], p[1]->v * w[1], p[2]->v * w[2]);
        if (perspective) plane(5, w[0], w[1], w[2]);
        cmd.set_int(GpuCommand::A0, int(std::floor(std::min({p[0]->u, p[1]->u, p[2]->u}) + 0.5)));
        cmd.set_int(GpuCommand::A1, int(std::floor(std::max({p[0]->u, p[1]->u, p[2]->u}) + 0.5)));
        cmd.set_int(GpuCommand::A2, int(std::floor(std::min({p[0]->v, p[1]->v, p[2]->v}) + 0.5)));
        cmd.set_int(GpuCommand::A3, int(std::floor(std::max({p[0]->v, p[1]->v, p[2]->v}) + 0.5)));
    }
    cmd.w[GpuCommand::Flags] = GpuCommand::TriangleFloat | (textured ? GpuCommand::Textured : 0u) | (raw ? GpuCommand::Raw : 0u) |
        (blend ? GpuCommand::Blend : 0u) | (dither ? GpuCommand::Dither : 0u) | (constant ? GpuCommand::Constant : 0u) |
        (perspective ? GpuCommand::Perspective : 0u) |
        (bc ? GpuCommand::InclusiveBc : 0u) | (ca ? GpuCommand::InclusiveCa : 0u) | (ab ? GpuCommand::InclusiveAb : 0u);
    cmd.w[GpuCommand::Page] = page_; cmd.w[GpuCommand::Window] = window_; cmd.w[GpuCommand::Clut] = clut;
    cmd.set_int(GpuCommand::R, v[0]->r); cmd.set_int(GpuCommand::G, v[0]->g); cmd.set_int(GpuCommand::B, v[0]->b);
    queue_vram(cmd, textured, clut);
}
void PrimitiveRenderer::copy_vram(const PrimitiveRenderer& source, int sx, int sy, int width, int height, int dx, int dy) {
    if (width <= 0 || height <= 0) return;
    auto& src = const_cast<PrimitiveRenderer&>(source);
    if (on_gpu() && src.gpu_.alive() && src.gpu_.backend == gpu_.backend && src.gpu_.vram) {
        src.flush_gpu();
        flush_gpu();
        gpu_.backend->copy_rect(src.gpu_.vram, sx, sy, gpu_.vram, dx, dy, width, height);
        gpu_.vram_stale = true;
        return;
    }
    source.sync_vram();
    std::vector<std::uint16_t> block(std::size_t(width) * height);
    for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x) block[std::size_t(y) * width + x] = source.pixel(sx + x, sy + y);
    upload(dx, dy, width, height, block);
}
void PrimitiveRenderer::copy_target(const PrimitiveRenderer& source, int x, int y) {
    auto& src = const_cast<PrimitiveRenderer&>(source);
    if (!has_output_target() || !src.has_output_target() || &src == this) throw std::invalid_argument("copy_target needs two output targets");
    const int width = std::min(src.target_width_, target_width_ - x), height = std::min(src.target_height_, target_height_ - y);
    if (x < 0 || y < 0 || width <= 0 || height <= 0) return;
    src.flush_target();
    flush_target();
    const bool src_gpu = src.gpu_.backend && src.gpu_.alive() && src.gpu_.target;
    const bool dst_gpu = gpu_.backend && gpu_.alive() && gpu_.target;
    if (src_gpu && dst_gpu && src.gpu_.backend == gpu_.backend) {
        gpu_.backend->copy_rect(src.gpu_.target, 0, 0, gpu_.target, x, y, width, height);
        return;
    }
    std::vector<std::uint16_t> block(std::size_t(width) * height);
    if (src_gpu) src.gpu_.backend->read(src.gpu_.target, 0, 0, width, height, block.data());
    else for (int row = 0; row < height; ++row)
        std::copy_n(src.target_.data() + std::size_t(row) * src.target_width_, width, block.data() + std::size_t(row) * width);
    if (dst_gpu) { gpu_.backend->write(gpu_.target, x, y, width, height, block.data()); return; }
    for (int row = 0; row < height; ++row)
        std::copy_n(block.data() + std::size_t(row) * width, width, target_.data() + std::size_t(y + row) * target_width_ + x);
}
// Output-target frame as ARGB8888 from the GPU target surface.
void read_gpu_target(GpuBackend& backend, GpuBackend::Surface surface, int width, int height, Image& image) {
    static const auto palette = palette_table();
    std::vector<std::uint16_t> pixels(std::size_t(width) * height);
    backend.read(surface, 0, 0, width, height, pixels.data());
    image.width = width; image.height = height; image.pixels.resize(pixels.size());
    for (std::size_t i = 0; i < pixels.size(); ++i) image.pixels[i] = palette[pixels[i] & 0x7fff];
}
}
