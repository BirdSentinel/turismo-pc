// Shared definitions of the Vulkan primitive rasterizer. Must match
// pc/gpu_backend.hpp (GpuCommand layout) and the software rasterizer in
// pc/gpu.cpp, which these shaders reproduce pixel for pixel.
#extension GL_EXT_buffer_reference : require
#extension GL_EXT_shader_explicit_arithmetic_types_int64 : require
#extension GL_EXT_shader_16bit_storage : require

layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Words { uint w[]; };
layout(buffer_reference, std430, buffer_reference_align = 8) readonly buffer Words64 { int64_t q[]; };
layout(buffer_reference, std430, buffer_reference_align = 4) buffer Uints { uint v[]; };
layout(buffer_reference, std430, buffer_reference_align = 2) buffer Pixels { uint16_t p[]; };
layout(buffer_reference, std430, buffer_reference_align = 16) readonly buffer Bounds { ivec4 b[]; };

// GpuCommand: 64 words.
const uint CMD_WORDS = 64u;
const uint W_X0 = 0u, W_Y0 = 1u, W_X1 = 2u, W_Y1 = 3u, W_FLAGS = 4u, W_PAGE = 5u, W_WINDOW = 6u, W_CLUT = 7u;
const uint W_R = 8u, W_G = 9u, W_B = 10u, W_COLOR = 11u, W_A0 = 12u, W_A1 = 13u, W_A2 = 14u, W_A3 = 15u;
const uint W_DATA = 16u;     // floats or int64 attribute gradients
const uint Q_EDGES = 23u;    // int64 index of the edge functions (word 46)

const uint KIND_TRI_FLOAT = 0u, KIND_TRI_Q12 = 1u, KIND_RECT = 2u, KIND_LINE_TARGET = 3u, KIND_LINE_VRAM = 4u;
const uint F_TEXTURED = 1u << 8, F_RAW = 1u << 9, F_BLEND = 1u << 10, F_DITHER = 1u << 11, F_CONSTANT = 1u << 12;
const uint F_PERSPECTIVE = 1u << 13, F_FORCE_MASK = 1u << 14, F_CHECK_MASK = 1u << 15;
const uint F_INC_BC = 1u << 16, F_INC_CA = 1u << 17, F_INC_AB = 1u << 18;
