extern unsigned char g_gtmain_xa_track_finished_flag;
extern int errno;
extern unsigned char **g_gtmain_cd_stream_ring_ptrs;
extern unsigned char *g_gtmain_cd_stream_cur_dst;
extern int g_gtmain_cd_stream_ring_idx;
extern int g_gtmain_cd_stream_buffered_cnt;
extern int g_gtmain_cd_stream_rem_sectors;
void cd_set_sector_cb(void (*)(void));
void cd_read_from_sector(unsigned int);
int cd_lz_next_sector(void);
void cd_read_wait(void);
void cd_lz_sector_cb(void);

#define GET_BYTE(out) do { \
    if (rem == 0) { \
        if (cd_lz_next_sector() < 0) goto err; \
    } \
    (out) = *cur; \
    pos++; \
    cur++; \
    rem = pos & 0x7ff; \
    if (pos == 0x8000) { \
        pos = 0; \
        cur = &ring[0][0]; \
    } \
} while (0)

int cd_read_lz_sync(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len)
{
    unsigned char *ptrs[16];
    unsigned char ring[16][2048];
    int ret;
    int i;
    int pos;
    int rem;
    register unsigned char *cur __asm__("$19");
    unsigned char *d = dst;

    for (i = 0; i < 16; i++) {
        ptrs[i] = ring[i];
    }
    {
        register unsigned char **pp __asm__("$3") = ptrs;
        register unsigned char *base __asm__("$2");
        register void (*cb)(void) __asm__("$4");
        register unsigned int sectors __asm__("$2");
        __asm__ volatile("" : "=r"(pp) : "0"(pp));
        pos = offset & 0x7ff;
        base = &ring[0][0];
        cur = base + pos;
        cb = cd_lz_sector_cb;
        __asm__ volatile("" : "=r"(cb) : "0"(cb));
        g_gtmain_cd_stream_cur_dst = base;
        sectors = (pos + src_len + 2047) >> 11;
        __asm__ volatile("" : "=r"(sectors) : "0"(sectors));
        g_gtmain_cd_stream_ring_ptrs = pp;
        g_gtmain_cd_stream_ring_idx = 0;
        g_gtmain_cd_stream_buffered_cnt = 0;
        g_gtmain_cd_stream_rem_sectors = sectors;
        cd_set_sector_cb(cb);
    }
    cd_read_from_sector(offset >> 11);
    ret = -1;
    errno = 5;
    rem = 0;
    while (out_len != 0) {
        register int flags __asm__("$23");
        GET_BYTE(flags);
        for (i = 8; out_len != 0 && i != 0; i--, flags >>= 1) {
            if (!(flags & 1)) {
                unsigned char b;
                if (rem == 0) {
                    if (cd_lz_next_sector() < 0) goto err;
                }
                pos++;
                b = *cur++;
                rem = pos & 0x7ff;
                *d++ = b;
                if (pos == 0x8000) {
                    pos = 0;
                    cur = &ring[0][0];
                }
                out_len--;
            } else {
                unsigned int len;
                unsigned int dist;
                unsigned char *src;
                GET_BYTE(len);
                GET_BYTE(dist);
                if (!(dist & 0x80)) {
                    dist &= 0x7f;
                } else {
                    register unsigned int hi __asm__("$2") = dist & 0x7f;
                    int lo;
                    __asm__("" : "=r"(hi) : "0"(hi));
                    dist = hi << 8;
                    if (rem == 0) {
                        if (cd_lz_next_sector() < 0) goto err;
                    }
                    pos++;
                    lo = *cur++;
                    rem = pos & 0x7ff;
                    dist |= lo;
                    if (pos == 0x8000) {
                        pos = 0;
                        cur = &ring[0][0];
                    }
                }
                len += 3;
                dist += 1;
                src = d - dist;
                if (out_len < len) {
                    len = out_len;
                }
                out_len -= len;
                while (len-- != 0) {
                    *d++ = *src++;
                }
            }
        }
    }
    ret = 0;
    errno = 0;
err:
    g_gtmain_xa_track_finished_flag = 1;
    cd_read_wait();
    return ret;
}
