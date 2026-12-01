extern int *g_gtos_cd_ring_ptrs;
extern int g_gtos_cd_ring_cur_dst;
extern int g_gtos_cd_ring_write_idx;
extern int g_gtos_cd_ring_queued_cnt;
extern int g_gtos_cd_ring_rem_sectors;
int CdGetSector();

int cd_lz77_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    int *ptrs;

    CdGetSector(g_gtos_cd_ring_cur_dst, 512);
    idx = g_gtos_cd_ring_write_idx;
    cnt = g_gtos_cd_ring_queued_cnt;
    rem = g_gtos_cd_ring_rem_sectors;
    ptrs = g_gtos_cd_ring_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_gtos_cd_ring_write_idx = idx;
    g_gtos_cd_ring_cur_dst = ptrs[idx];
    cnt++;
    rem--;
    g_gtos_cd_ring_queued_cnt = cnt;
    g_gtos_cd_ring_rem_sectors = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}

#include <sys/types.h>
#include <libapi.h>
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtos_cd_drive_ready_state;
extern int g_gtos_cd_read_cur_lba;
int cd_is_idle();
void cd_read_begin_lba();
int cd_set_sector_cb_gtos(int);

int cd_lz77_wait_sector(void)
{
    EnterCriticalSection();
    if (g_gtos_cd_ring_queued_cnt != 0) {
        g_gtos_cd_ring_queued_cnt--;
    }
    ExitCriticalSection();
    for (;;) {
        if (g_gtos_cd_ring_queued_cnt != 0) {
            return 0;
        }
        if (cd_is_idle() != 0) {
            if (g_gtos_cd_drive_ready_state == 4) {
                return -1;
            }
            cd_set_sector_cb_gtos((int)cd_lz77_sector_cb);
            cd_read_begin_lba(g_gtos_cd_read_cur_lba);
        }
    }
}
#else
extern int g_gtos_cd_read_cur_lba;
int cd_is_idle();
void cd_read_begin_lba();

int cd_lz77_wait_sector(void)
{
    int v1;
    int v2;
    int v3;

    v1 = g_gtos_cd_ring_queued_cnt;
    v2 = 0;
    if (v1 != 0) {
        goto L_800375b8;
    }
    do {
        v2 = cd_is_idle();
    } while (v2 == 0 && g_gtos_cd_ring_queued_cnt == 0);
    if (g_gtos_cd_ring_queued_cnt != 0) {
L_800375b8: ;
        EnterCriticalSection();
        g_gtos_cd_ring_queued_cnt -= 0x1;
        ExitCriticalSection();
        if (v2 != 0 && g_gtos_cd_ring_rem_sectors != 0) {
            cd_read_begin_lba(g_gtos_cd_read_cur_lba);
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
