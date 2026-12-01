#ifndef GT_RENDER_H
#define GT_RENDER_H

#define UNPACK_V0(dst, verts, w0) do { \
    register unsigned int _o __asm__("$2") = ((w0) & 0x1ff) << 3; \
    (dst) = (SVECTOR *)((char *)(verts) + _o); \
} while (0)

#define UNPACK_V1(dst, verts, w0) do { \
    register unsigned int _o __asm__("$2") = ((w0) >> 6) & 0xff8; \
    (dst) = (SVECTOR *)((char *)(verts) + _o); \
} while (0)

#define UNPACK_V2(dst, verts, w0) do { \
    register unsigned int _o __asm__("$2") = ((w0) >> 15) & 0xff8; \
    (dst) = (SVECTOR *)((char *)(verts) + _o); \
} while (0)

#define ADD_PRIM(ot, p) do { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(p) : "memory"); \
} while (0)

#define GTE_SWC2(reg, mem) __asm__ ("swc2 $" #reg ", %0" : "=m"(mem))
#define GTE_SWC2_V(reg, mem) __asm__ volatile ("swc2 $" #reg ", %0" : "=m"(mem))
#define GTE_LWC2(reg, mem) __asm__ volatile ("lwc2 $" #reg ", %0" : : "m"(mem))
#define GTE_MFC2(reg, dst) __asm__ volatile ("mfc2 %0, $" #reg : "=r"(dst))

#define GTE_MTC2_6(a, b, c, d, e, f) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %0, $0\n\t" \
    "mtc2 %1, $1\n\t" \
    "mtc2 %2, $2\n\t" \
    "mtc2 %3, $3\n\t" \
    "mtc2 %4, $4\n\t" \
    "mtc2 %5, $5\n\t" \
    ".set reorder" \
    : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e), "r"(f))

#define GTE_LOAD_RGB_AND_OPZ(rgb_mem, opz) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $6, %1\n\t" \
    "mfc2 %0, $24\n\t" \
    ".set reorder" \
    : "=r"(opz) : "m"(rgb_mem))

#define GTE_LOAD_V012(v0, v1, v2) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, 0(%0)\n\t" \
    "lwc2 $1, 4(%0)\n\t" \
    "lwc2 $2, 0(%1)\n\t" \
    "lwc2 $3, 4(%1)\n\t" \
    "lwc2 $4, 0(%2)\n\t" \
    "lwc2 $5, 4(%2)\n\t" \
    ".set reorder" \
    : : "r"(v0), "r"(v1), "r"(v2))

#define GTE_LOAD_V0(v) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, 0(%0)\n\t" \
    "lwc2 $1, 4(%0)\n\t" \
    ".set reorder" \
    : : "r"(v))

#define GTE_LOAD_V1(v) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $2, 0(%0)\n\t" \
    "lwc2 $3, 4(%0)\n\t" \
    ".set reorder" \
    : : "r"(v))

#define GTE_LOAD_V2(v) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $4, 0(%0)\n\t" \
    "lwc2 $5, 4(%0)\n\t" \
    ".set reorder" \
    : : "r"(v))

#define GTE_RTPT() __asm__ volatile ("nop; nop; c2 0x280030")
#define GTE_RTPS() __asm__ volatile ("nop; nop; c2 0x180001")
#define GTE_NCLIP() __asm__ volatile ("nop; nop; c2 0x1400006")
#define GTE_ENV0() __asm__ volatile ("nop; nop; c2 0x4a2012")
#define GTE_ENV1() __asm__ volatile ("nop; nop; c2 0x4aa012")
#define GTE_ENV2() __asm__ volatile ("nop; nop; c2 0x4b2012")

#define SWL_OFF(val, base, off) __asm__ volatile ("swl %0, " #off "(%1)" : : "r"(val), "r"(base) : "memory")
#define LWL_OFF(dst, base, off) __asm__ volatile ("lwl %0, " #off "(%1)" : "=r"(dst) : "r"(base))
#define LWR_OFF(dst, base, off) __asm__ volatile ("lwr %0, " #off "(%1)" : "=r"(dst) : "r"(base), "0"(dst))
#define LWR_NEW(dst, base, off) __asm__ volatile ("lwr %0, " #off "(%1)" : "=r"(dst) : "r"(base))

#define EMIT_ENV_TRI(ctx, pkt, ot_e, w1, w2, tag_val) do { \
    register SVECTOR *_norms __asm__("$3"); \
    register unsigned int _no __asm__("$2"); \
    register SVECTOR *_np __asm__("$2"); \
    unsigned int _rgb, _ct, _sh, _tmp; \
    int _u, _v; \
    GTE_SWC2_V(12, *(unsigned int *)((pkt) + 24)); \
    GTE_SWC2_V(13, *(unsigned int *)((pkt) + 16)); \
    GTE_SWC2_V(14, *(unsigned int *)((pkt) + 8)); \
    _no = ((w1) >> 6) & 0x1ff8; \
    _norms = (ctx)->normals; \
    _np = (SVECTOR *)((char *)_norms + _no); \
    GTE_LOAD_V0(_np); \
    _no = ((w1) >> 16) & 0x1ff8; \
    _np = (SVECTOR *)((char *)_norms + _no); \
    GTE_ENV0(); \
    _rgb = (ctx)->env_rgb3; \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    (pkt)[12] = _u; \
    (pkt)[13] = _v; \
    GTE_ENV1(); \
    _no = ((w2) & 0x3ff) << 3; \
    _norms = (SVECTOR *)((char *)_norms + _no); \
    GTE_LOAD_V2(_norms); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    (pkt)[20] = _u; \
    (pkt)[21] = _v; \
    GTE_ENV2(); \
    _ct = (ctx)->env_clut_tp; \
    *(unsigned int *)(pkt) = (tag_val); \
    *(unsigned short *)((pkt) + 14) = _ct; \
    *(unsigned int *)((pkt) + 4) = _rgb; \
    *(unsigned short *)((pkt) + 22) = _ct >> 16; \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    (pkt)[28] = _u; \
    _sh = (unsigned int)(pkt) << 8; \
    (pkt)[29] = _v; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot_e)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
    (pkt) += 32; \
} while (0)

#define EMIT_ENV_QUAD(ctx, pkt, ot_e, w1, w2) do { \
    register SVECTOR *_norms __asm__("$3"); \
    register unsigned int _no __asm__("$2"); \
    register SVECTOR *_np __asm__("$2"); \
    unsigned int _sxy1 = (ctx)->sub_verts[1].sxy; \
    unsigned int _rgb, _ct, _sh, _tmp; \
    int _u, _v; \
    GTE_SWC2_V(12, *(unsigned int *)((pkt) + 32)); \
    GTE_SWC2_V(13, *(unsigned int *)((pkt) + 8)); \
    GTE_SWC2_V(14, *(unsigned int *)((pkt) + 24)); \
    *(unsigned int *)((pkt) + 16) = _sxy1; \
    _no = ((w1) >> 6) & 0x1ff8; \
    _norms = (ctx)->normals; \
    _np = (SVECTOR *)((char *)_norms + _no); \
    GTE_LOAD_V0(_np); \
    _no = ((w1) >> 16) & 0x1ff8; \
    _np = (SVECTOR *)((char *)_norms + _no); \
    GTE_ENV0(); \
    _rgb = (ctx)->env_rgb4; \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    (pkt)[12] = _u; \
    (pkt)[13] = _v; \
    GTE_ENV1(); \
    _no = ((w2) & 0x3ff) << 3; \
    _np = (SVECTOR *)((char *)_norms + _no); \
    GTE_LOAD_V2(_np); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    (pkt)[20] = _u; \
    (pkt)[21] = _v; \
    GTE_ENV2(); \
    _no = ((w2) >> 7) & 0x1ff8; \
    _norms = (SVECTOR *)((char *)_norms + _no); \
    GTE_LOAD_V0(_norms); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    (pkt)[36] = _u; \
    (pkt)[37] = _v; \
    GTE_ENV0(); \
    _ct = (ctx)->env_clut_tp; \
    *(unsigned int *)(pkt) = 0x09000000; \
    *(unsigned short *)((pkt) + 14) = _ct; \
    *(unsigned int *)((pkt) + 4) = _rgb; \
    *(unsigned short *)((pkt) + 22) = _ct >> 16; \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    (pkt)[28] = _u; \
    _sh = (unsigned int)(pkt) << 8; \
    (pkt)[29] = _v; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot_e)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
    (pkt) += 40; \
} while (0)

#endif
