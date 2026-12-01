#ifndef GT_MESH_RENDER_H
#define GT_MESH_RENDER_H

#define GTE_LWC2_V3_SAVE0(v0, v1, v2, m0, m1) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, 0(%2)\n\t" \
    "lwc2 $1, 4(%2)\n\t" \
    "lwc2 $2, 0(%3)\n\t" \
    "lwc2 $3, 4(%3)\n\t" \
    "swc2 $0, %0\n\t" \
    "swc2 $1, %1\n\t" \
    "lwc2 $4, 0(%4)\n\t" \
    "lwc2 $5, 4(%4)\n\t" \
    ".set reorder" \
    : "=m"(m0), "=m"(m1) : "r"(v0), "r"(v1), "r"(v2))

#endif
