#include "gpu.hpp"
#include <algorithm>
#include <stdexcept>
#include <cstdint>
#include <cmath>

namespace turismo {
namespace {
int sign11(unsigned value) { return static_cast<int>((value & 2047) ^ 1024) - 1024; }
std::uint16_t le16(std::span<const std::uint8_t> bytes, std::size_t offset) {
    if (offset > bytes.size() || bytes.size() - offset < 2) throw std::runtime_error("Truncated TIM upload");
    return bytes[offset] | (std::uint16_t(bytes[offset + 1]) << 8);
}
std::uint32_t le32(std::span<const std::uint8_t> bytes, std::size_t offset) {
    return le16(bytes, offset) | (std::uint32_t(le16(bytes, offset + 2)) << 16);
}
std::uint16_t rgb(int r, int g, int b) {
    return static_cast<std::uint16_t>(std::clamp(r, 0, 31) | (std::clamp(g, 0, 31) << 5) | (std::clamp(b, 0, 31) << 10));
}
std::uint16_t modulate(std::uint16_t t, int r, int g, int b) {
    return static_cast<std::uint16_t>((t & 0x8000) | rgb(((t & 31) * r) >> 7, (((t >> 5) & 31) * g) >> 7, (((t >> 10) & 31) * b) >> 7));
}
std::uint16_t quantize(int r,int g,int b,int x,int y,bool dither) {
    // PSX-SPX, "24bit RGB to 15bit RGB Dithering". Coordinates are
    // framebuffer coordinates, after draw offsets, before 5-bit conversion.
    static constexpr int matrix[4][4]={{-4,0,-3,1},{2,-2,3,-1},{-3,1,-4,0},{3,-1,2,-2}};
    int offset=dither?matrix[y&3][x&3]:0;
    return rgb(std::clamp(r+offset,0,255)>>3,std::clamp(g+offset,0,255)>>3,std::clamp(b+offset,0,255)>>3);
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
    return pixels_[std::size_t(y & 511) * 1024 + (x & 1023)];
}
void PrimitiveRenderer::upload(int x, int y, int width, int height, std::span<const std::uint16_t> data) {
    if (width <= 0 || height <= 0 || width > 1024 || height > 512 || data.size() != std::size_t(width) * height)
        throw std::runtime_error("Invalid VRAM image dimensions");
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
    int mask_x = (window_ & 31) * 8, mask_y = ((window_ >> 5) & 31) * 8;
    u = ((u & 255) & ~mask_x) | (((window_ >> 10) & 31) * 8 & mask_x);
    v = ((v & 255) & ~mask_y) | (((window_ >> 15) & 31) * 8 & mask_y);
    int base_x = (page_ & 15) * 64, base_y = (page_ & 16) * 16;
    int depth = (page_ >> 7) & 3;
    if (depth == 2) return pixel(base_x + u, base_y + v);
    if (depth > 2) throw std::runtime_error("Reserved texture depth");
    auto texel = pixel(base_x + (u >> (depth == 0 ? 2 : 1)), base_y + v);
    unsigned index = depth == 0 ? (texel >> ((u & 3)*4)) & 15 : (texel >> ((u & 1)*8)) & 255;
    return pixel(static_cast<int>((clut & 63) * 16 + index), static_cast<int>((clut >> 6) & 511));
}
void PrimitiveRenderer::put(int x, int y, std::uint16_t color, bool blend) {
    if (x < clip_left_ || x > clip_right_ || y < clip_top_ || y > clip_bottom_ || x < 0 || x >= 1024 || y < 0 || y >= 512) return;
    auto& dst = pixels_[std::size_t(y) * 1024 + x];
    if (check_mask_ && (dst & 0x8000)) return;
    if (blend) {
        auto channel = [&](int shift) {
            int bg = (dst >> shift) & 31, fg = (color >> shift) & 31;
            switch ((page_ >> 5) & 3) {
            case 0: return (bg + fg) / 2;
            case 1: return std::min(31, bg + fg);
            case 2: return std::max(0, bg - fg);
            default: return std::min(31, bg + fg / 4);
            }
        };
        color = static_cast<std::uint16_t>((color & 0x8000) | rgb(channel(0), channel(5), channel(10)));
    }
    dst = static_cast<std::uint16_t>(color | (force_mask_ ? 0x8000 : 0));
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
        std::max({vertices[0].y,vertices[1].y,vertices[2].y})-std::min({vertices[0].y,vertices[1].y,vertices[2].y}) > 511) return;
    bool dither=(page_&0x200) && (textured?!raw:gouraud);
    triangle_precise(vertices, precise.data(), clut, textured, raw, blend, dither);
}
void PrimitiveRenderer::submit(std::span<const std::uint32_t> words) {
    if (words.empty()) throw std::runtime_error("Empty primitive");
    std::size_t pos = 0;
    auto next = [&]() { if (pos == words.size()) throw std::runtime_error("Truncated primitive"); return words[pos++]; };
    while (pos < words.size()) {
        auto command = next();
        auto op = command >> 24;
        switch (op) {
        case 0: continue;
        case 0xe1: page_ = command & 0x3fff; continue;
        case 0xe2: window_ = command & 0xfffff; continue;
        case 0xe3: clip_left_ = command & 1023; clip_top_ = (command >> 10) & 511; continue;
        case 0xe4: clip_right_ = command & 1023; clip_bottom_ = (command >> 10) & 511; continue;
        case 0xe5: offset_x_ = sign11(command); offset_y_ = sign11(command >> 11); continue;
        case 0xe6: force_mask_ = (command & 1) != 0; check_mask_ = (command & 2) != 0; continue;
        }
        bool textured = (op & 4) != 0, blend = (op & 2) != 0, raw = (op & 1) != 0;
        if (op == 0x40 || op == 0x42) {
            auto a=next(), b=next();
            int x=sign11(a)+offset_x_, y=sign11(a>>16)+offset_y_;
            int end_x=sign11(b)+offset_x_, end_y=sign11(b>>16)+offset_y_;
            int dx=std::abs(end_x-x), dy=-std::abs(end_y-y);
            if(dx>1023 || -dy>511)continue;
            int left=std::min(x,end_x),top=std::min(y,end_y);
            int shift_x=sign11(unsigned(left))-left,shift_y=sign11(unsigned(top))-top;
            x+=shift_x;end_x+=shift_x;y+=shift_y;end_y+=shift_y;
            // Hardware octant captures (psx.wiki, gpuraster_safe/03LIN):
            // reverse endpoints preserve coverage. X half-pixels round down;
            // Y ties follow the slope after ordering endpoints left-to-right.
            // Keep the full segment while clipping so its phase cannot shift.
            if(x>end_x){std::swap(x,end_x);std::swap(y,end_y);}
            const int steps=std::max(dx,-dy);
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
            triangle(vertices[0], vertices[1], vertices[2], clut, textured, raw, blend,dither);
            if (count == 4) triangle(vertices[1], vertices[3], vertices[2], clut, textured, raw, blend,dither);
            continue;
        }
        throw std::runtime_error("Unsupported native draw packet: " + std::to_string(op));
    }
}
Image PrimitiveRenderer::read_display(int x, int y, int width, int height) const {
    if (width <= 0 || height <= 0 || width > 1024 || height > 512) throw std::runtime_error("Invalid display rectangle");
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
