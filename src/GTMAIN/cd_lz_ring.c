extern int *g_gtmain_cd_stream_ring_ptrs;
extern int g_gtmain_cd_stream_cur_dst;
extern int g_gtmain_cd_stream_ring_idx;
extern int g_gtmain_cd_stream_buffered_cnt;
extern int g_gtmain_cd_stream_rem_sectors;
void CdGetSector(int, int);

int cd_lz_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    int *ptrs;

    CdGetSector(g_gtmain_cd_stream_cur_dst, 512);
    idx = g_gtmain_cd_stream_ring_idx;
    cnt = g_gtmain_cd_stream_buffered_cnt;
    rem = g_gtmain_cd_stream_rem_sectors;
    ptrs = g_gtmain_cd_stream_ring_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_gtmain_cd_stream_ring_idx = idx;
    g_gtmain_cd_stream_cur_dst = ptrs[idx];
    cnt++;
    rem--;
    g_gtmain_cd_stream_buffered_cnt = cnt;
    g_gtmain_cd_stream_rem_sectors = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}

#include <sys/types.h>
#include <libapi.h>
extern int g_gtmain_cd_read_lba;
int cd_read_is_idle();
void cd_read_from_sector();
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_cd_status_code_us;
int cd_set_sector_cb();
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int cd_lz_next_sector(void)
{
    EnterCriticalSection();
    if (g_gtmain_cd_stream_buffered_cnt != 0) {
        g_gtmain_cd_stream_buffered_cnt--;
    }
    ExitCriticalSection();
    for (;;) {
        if (g_gtmain_cd_stream_buffered_cnt != 0) {
            return 0;
        }
        if (cd_read_is_idle() != 0) {
            if (g_gtmain_cd_status_code_us == 4) {
                return -1;
            }
            cd_set_sector_cb(cd_lz_sector_cb);
            cd_read_from_sector(g_gtmain_cd_read_lba);
        }
    }
}
#else
int cd_lz_next_sector(void)
{
    int v1;
    int v2;
    int v3;

    v1 = g_gtmain_cd_stream_buffered_cnt;
    v2 = 0;
    if (v1 != 0) {
        goto L_80071540;
    }
    do {
        v2 = cd_read_is_idle();
    } while (v2 == 0 && g_gtmain_cd_stream_buffered_cnt == 0);
    if (g_gtmain_cd_stream_buffered_cnt != 0) {
L_80071540: ;
        EnterCriticalSection();
        g_gtmain_cd_stream_buffered_cnt -= 0x1;
        ExitCriticalSection();
        if (v2 != 0 && g_gtmain_cd_stream_rem_sectors != 0) {
            cd_read_from_sector(g_gtmain_cd_read_lba);
            v3 = 0;
        } else {
            v3 = 0;
        }
    } else {
        v3 = -1;
    }
    return v3;
}
#endif
