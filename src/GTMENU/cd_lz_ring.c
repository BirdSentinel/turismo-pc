#include <sys/types.h>
#include <libapi.h>
#include "cd_read_async.h"

extern unsigned char g_gtmenu_cd_status_code_west;
extern int *g_gtmenu_cd_ring_sector_ptrs;
extern int g_gtmenu_cd_ring_cur_dst;
extern int g_gtmenu_cd_ring_slot_idx;
extern int g_gtmenu_cd_ring_buffered_count;
extern int g_gtmenu_cd_ring_sectors_left;
int cd_is_idle_gtmenu(void);

int cd_lz_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    int *ptrs;

    CdGetSector(g_gtmenu_cd_ring_cur_dst, 512);
    idx = g_gtmenu_cd_ring_slot_idx;
    cnt = g_gtmenu_cd_ring_buffered_count;
    rem = g_gtmenu_cd_ring_sectors_left;
    ptrs = g_gtmenu_cd_ring_sector_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_gtmenu_cd_ring_slot_idx = idx;
    g_gtmenu_cd_ring_cur_dst = ptrs[idx];
    cnt++;
    rem--;
    g_gtmenu_cd_ring_buffered_count = cnt;
    g_gtmenu_cd_ring_sectors_left = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int cd_lz_wait_sector(void)
{
    EnterCriticalSection();
    if (g_gtmenu_cd_ring_buffered_count != 0) {
        g_gtmenu_cd_ring_buffered_count--;
    }
    ExitCriticalSection();
    for (;;) {
        if (g_gtmenu_cd_ring_buffered_count != 0) {
            return 0;
        }
        if (cd_is_idle_gtmenu() != 0) {
            if (g_gtmenu_cd_status_code_west == 4) {
                return -1;
            }
            cd_read_set_sector_cb(cd_lz_sector_cb);
            cd_read_start_sector(g_gtmenu_cd_cur_sector_lba);
        }
    }
}
#else
int cd_lz_wait_sector(void)
{
    int v1;
    int v2;
    int v3;

    v1 = g_gtmenu_cd_ring_buffered_count;
    v2 = 0;
    if (v1 != 0) {
        goto L_800151b4;
    }
    do {
        v2 = cd_is_idle_gtmenu();
    } while (v2 == 0 && g_gtmenu_cd_ring_buffered_count == 0);
    if (g_gtmenu_cd_ring_buffered_count != 0) {
L_800151b4: ;
        EnterCriticalSection();
        g_gtmenu_cd_ring_buffered_count -= 0x1;
        ExitCriticalSection();
        if (v2 != 0 && g_gtmenu_cd_ring_sectors_left != 0) {
            cd_read_start_sector(g_gtmenu_cd_cur_sector_lba);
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
