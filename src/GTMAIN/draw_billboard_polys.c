typedef struct {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned int rgb;
    unsigned int uv0;
    unsigned int uv1;
    unsigned int uv2;
} BillboardPoly2E0DC;

typedef struct {
    short x, y, z, pad;
} BillboardVec2E0DC;

typedef struct {
    char lead_padding[40];
    unsigned short ot_shift;
    char pad2a[184 - 42];
    BillboardVec2E0DC v[4];
    char after_vertices_padding[866 - 216];
    short f866;
    unsigned short f868;
    char before_fog_lut_padding[920 - 870];
    unsigned short *fog_lut;
    unsigned int *ot;
    unsigned char *pkt;
} RenderCtx2E0DC;

void *draw_billboard_polys(RenderCtx2E0DC *ctx, void *poly_ptr, int count)
{
    BillboardPoly2E0DC *poly = poly_ptr;
    BillboardVec2E0DC *buf;
    unsigned char *pkt;
    unsigned int *ot;
    unsigned short *fog_lut;
    unsigned int ot_shift;

    buf = ctx->v;
    if (count == 0) {
        return poly;
    }
    {
        int a = ctx->f866 << 16;
        unsigned int b = ctx->f868;
        __asm__ volatile (".set noreorder\n\tctc2 %0, $8" : : "r"(b));
        __asm__ volatile ("ctc2 %0, $9" : : "r"(a));
        __asm__ volatile ("ctc2 %0, $10\n\tctc2 %0, $11\n\tctc2 %0, $12\n\t.set reorder" : : "r"(0));
    }
    pkt = ctx->pkt;
    ot = ctx->ot;
    fog_lut = ctx->fog_lut;
    ot_shift = ctx->ot_shift;
    while (count-- != 0) {
        unsigned int w8;
        int x;
        int w4;
        int h, hy, flags, y, dx, rx, dy, lx, lz;
        int flag, sxy0, sz0, sz1, sz2, sz3;
        unsigned int *ot_e;

        w8 = poly->w8;
        x = poly->w0;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(w8 & 0xffff));
        h = w8 >> 16;
        *(unsigned int *)buf = x;
        __asm__ volatile ("nop; nop; c2 0x4be012");
        x = buf[0].x;
        y = buf[0].y;
        w4 = poly->w4;
        flags = w4 >> 16;
        __asm__ volatile ("mfc2 %0, $9" : "=r"(dx));
        __asm__ volatile ("mfc2 %0, $10" : "=r"(dy));
        lx = x - dx;
        hy = y + h;
        lz = w4 + dy;
        buf[0].x = lx;
        buf[0].y = hy;
        buf[0].z = lz;
        __asm__ volatile (".set noreorder\n\tlwc2 $0, 0(%0)" : : "r"(buf));
        __asm__ volatile ("lwc2 $1, 4(%0)" : : "r"(buf));
        __asm__ volatile ("add %0, %1, %2" : "=r"(rx) : "r"(x), "0"(dx));
        __asm__ volatile ("sub %0, %1, %2\n\t.set reorder" : "=r"(w4) : "0"(w4), "r"(dy));
        __asm__ volatile ("nop; nop; c2 0x180001");
        __asm__ volatile ("lwc2 $6, %0" : : "m"(poly->rgb));
        buf[1].x = rx;
        buf[1].y = hy;
        buf[1].z = w4;
        buf[2].x = lx;
        buf[2].y = y;
        buf[2].z = lz;
        buf[3].x = rx;
        buf[3].y = y;
        buf[3].z = w4;
        __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
        __asm__ volatile ("swc2 $14, %0" : "=m"(*(unsigned int *)(pkt + 8)));
        __asm__ volatile ("mfc2 %0, $14" : "=r"(sxy0));
        __asm__ volatile ("mfc2 %0, $19" : "=r"(sz0));
        __asm__ volatile (".set noreorder\n\tlwc2 $0, 8(%0)" : : "r"(buf));
        __asm__ volatile ("lwc2 $1, 12(%0)" : : "r"(buf));
        __asm__ volatile ("lwc2 $2, 16(%0)" : : "r"(buf));
        __asm__ volatile ("lwc2 $3, 20(%0)" : : "r"(buf));
        __asm__ volatile ("lwc2 $4, 24(%0)" : : "r"(buf));
        __asm__ volatile ("lwc2 $5, 28(%0)" : : "r"(buf));
        __asm__ volatile ("nop; nop; nop; nop; c2 0x280030\n\t.set reorder");
        if (flag >= 0) {
            unsigned int t1 = poly->uv0;
            unsigned int t2 = poly->uv1;
            unsigned int t3 = poly->uv2;
            *(unsigned int *)(pkt + 12) = t1;
            *(unsigned int *)(pkt + 20) = t2;
            *(unsigned int *)(pkt + 28) = t3;
            __asm__ volatile ("swl %0, 37(%1)" : : "r"(t3), "r"(pkt) : "memory");
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
            __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
            __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
            __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
            if (flag >= 0) {
                unsigned int tag;
                int s0;
                sz0 = (sz0 + sz1 + sz2 + sz3) >> 2;
                sz0 <<= ot_shift;
                sz0 >>= 13;
                if (sz0 >= 4096) {
                    sz0 = 4095;
                }
                if (flags & 1) {
                    flag = 0;
                } else {
                    flag = fog_lut[sz0];
                }
                ot_e = &ot[sz0];
                __asm__ volatile ("swc2 $12, %0" : "=m"(*(unsigned int *)(pkt + 16)));
                __asm__ volatile ("swc2 $13, %0" : "=m"(*(unsigned int *)(pkt + 24)));
                __asm__ volatile ("swc2 $14, %0" : "=m"(*(unsigned int *)(pkt + 32)));
                __asm__ volatile ("mfc2 %0, $12" : "=r"(s0));
                __asm__ volatile ("mfc2 %0, $13" : "=r"(sz3));
                __asm__ volatile ("mfc2 %0, $14" : "=r"(sz0));
                __asm__ volatile ("mtc2 %0, $8" : : "r"(flag));
                tag = 0x09000000;
                __asm__ volatile ("" : "=r"(tag) : "0"(tag));
                *(unsigned int *)pkt = tag;
                __asm__ volatile ("nop; nop; c2 0x780010");
                if (((sxy0 & s0 & sz3 & sz0) & 0x80008000) == 0) {
                    unsigned int sh, ot_next;
                    sh = (unsigned int)pkt << 8;
                    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot_e) : "memory");
                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                    __asm__ volatile ("swc2 $22, %0" : "=m"(*(unsigned int *)(pkt + 4)));
                    pkt += 40;
                }
            }
        }
        poly++;
    }
    ctx->pkt = pkt;
    return poly;
}
