#version 460
// Presents a frame (32-bit ARGB image, 15-bit surface or 24-bit VRAM
// display) letterboxed into the swapchain image, with the same pixel-art
// scaling SDL's SDL_SCALEMODE_PIXELART used: crisp texels, smooth seams.
#extension GL_EXT_buffer_reference : require
#extension GL_EXT_shader_explicit_arithmetic_types_int64 : require
#extension GL_EXT_shader_16bit_storage : require
layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Uints { uint v[]; };
layout(buffer_reference, std430, buffer_reference_align = 2) readonly buffer Pixels { uint16_t p[]; };

layout(push_constant) uniform Push {
    uint64_t source;
    int format;          // 0 ARGB8888, 1 BGR555 surface, 2 RGB24 VRAM
    int stride;          // pixels per source row (format 2: 1024 halfwords)
    int src_x, src_y, src_w, src_h;
    float dst_x, dst_y, dst_w, dst_h;
} pc;

layout(location = 0) out vec4 out_color;

vec3 texel(int x, int y) {
    x = clamp(x, 0, pc.src_w - 1); y = clamp(y, 0, pc.src_h - 1);
    if (pc.format == 0) {
        uint c = Uints(pc.source).v[uint(pc.src_y + y) * uint(pc.stride) + uint(pc.src_x + x)];
        return vec3(float((c >> 16) & 255u), float((c >> 8) & 255u), float(c & 255u)) / 255.0;
    }
    if (pc.format == 1) {
        uint c = uint(Pixels(pc.source).p[uint(pc.src_y + y) * uint(pc.stride) + uint(pc.src_x + x)]);
        uvec3 n = uvec3(c & 31u, (c >> 5) & 31u, (c >> 10) & 31u);
        return vec3((n << 3) | (n >> 2)) / 255.0;
    }
    Pixels vram = Pixels(pc.source);
    uint row = uint((pc.src_y + y) & 511) * 1024u;
    vec3 color;
    for (int component = 0; component < 3; ++component) {
        int byte_index = (pc.src_x * 2 + x * 3 + component) & 2047;
        uint word = uint(vram.p[row + uint(byte_index >> 1)]);
        color[component] = float((word >> uint((byte_index & 1) * 8)) & 255u);
    }
    return color / 255.0;
}

void main() {
    vec2 frag = gl_FragCoord.xy - vec2(pc.dst_x, pc.dst_y);
    if (frag.x < 0.0 || frag.y < 0.0 || frag.x >= pc.dst_w || frag.y >= pc.dst_h) { out_color = vec4(0.0, 0.0, 0.0, 1.0); return; }
    vec2 size = vec2(pc.src_w, pc.src_h);
    vec2 uv = frag / vec2(pc.dst_w, pc.dst_h);
    vec2 box = clamp(size / vec2(pc.dst_w, pc.dst_h), 1e-5, 1.0);
    vec2 tx = uv * size - 0.5 * box;
    vec2 offset = smoothstep(1.0 - box, vec2(1.0), fract(tx));
    vec2 p = floor(tx) + 0.5 + offset - 0.5;   // bilinear sample position in texel space
    vec2 i = floor(p), f = p - i;
    int x = int(i.x), y = int(i.y);
    vec3 top = mix(texel(x, y), texel(x + 1, y), f.x);
    vec3 bottom = mix(texel(x, y + 1), texel(x + 1, y + 1), f.x);
    out_color = vec4(mix(top, bottom, f.y), 1.0);
}
