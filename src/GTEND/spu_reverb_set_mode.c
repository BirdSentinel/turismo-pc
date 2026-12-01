typedef char *va_list;
#define va_arg(ap, type) (*(type *)(((ap) += sizeof(type)) - sizeof(type)))

extern unsigned short k_gtend_spu_reverb_base_addr[];
extern unsigned short g_gtend_spu_reverb_presets[][32];
extern signed char g_gtend_spu_reverb_active;

int spu_reverb_set_mode(int mode, ...)
{
    int m;
    va_list ap;
    unsigned short *spu;
    unsigned int *src;
    unsigned short *dst;
    int n;

    m = mode & 0xff;
    ap = (va_list)&mode + 4;
    if (m == 7 || m == 8) {
        int delay = va_arg(ap, int);
        unsigned int d = ((unsigned int)delay << 13) / 127;
        int half = (int)d >> 1;
        unsigned short *p = g_gtend_spu_reverb_presets[m];
        p[10] = d - p[0];
        p[11] = half - p[1];
        p[12] = p[13] + half;
        p[16] = p[17] + half;
        p[26] = p[28] + half;
        p[27] = p[29] + half;
    }
    if (m == 7) {
        int fb = va_arg(ap, int);
        fb = (fb << 7) + fb;
        fb <<= 8;
        {
            unsigned short *p = (unsigned short *)((unsigned int)g_gtend_spu_reverb_presets[mode & 0xff]);
            p[7] = fb / 127;
        }
    }
    spu = (unsigned short *)0x1f801c00;
    spu[194] = 0;
    spu[195] = 0;
    spu[213] &= ~0x80;
    spu[209] = k_gtend_spu_reverb_base_addr[m];
    src = (unsigned int *)g_gtend_spu_reverb_presets[m];
    dst = (unsigned short *)0x1f801dc0;
    n = 4;
    while (n--) {
        unsigned int w0 = src[0];
        unsigned int w1 = src[1];
        unsigned int w2 = src[2];
        unsigned int w3 = src[3];
        dst[0] = w0;
        dst[1] = w0 >> 16;
        dst[2] = w1;
        dst[3] = w1 >> 16;
        dst[4] = w2;
        dst[5] = w2 >> 16;
        dst[6] = w3;
        dst[7] = w3 >> 16;
        src += 4;
        dst += 8;
    }
    spu[213] |= 0x80;
    g_gtend_spu_reverb_active = 1;
    return (0x10000 - k_gtend_spu_reverb_base_addr[m]) << 3;
}
