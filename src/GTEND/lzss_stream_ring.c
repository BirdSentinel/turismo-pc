#include <sys/types.h>
#include <libapi.h>

extern unsigned char g_gtend_cd_error_code;
extern int *g_gtend_cd_ring_ptrs;
extern int g_gtend_cd_ring_write_ptr;
extern int g_gtend_cd_ring_write_idx;
extern int g_gtend_cd_ring_ready_count;
extern int g_gtend_cd_ring_sectors_left;
extern int g_gtend_cd_read_lba;
int cd_is_idle(void);
void cd_read_start(int);
void cd_read_set_sector_cb(int (*)(void));
void CdGetSector(int, int);

int lzss_ring_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    int *ptrs;

    CdGetSector(g_gtend_cd_ring_write_ptr, 512);
    idx = g_gtend_cd_ring_write_idx;
    cnt = g_gtend_cd_ring_ready_count;
    rem = g_gtend_cd_ring_sectors_left;
    ptrs = g_gtend_cd_ring_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_gtend_cd_ring_write_idx = idx;
    g_gtend_cd_ring_write_ptr = ptrs[idx];
    cnt++;
    rem--;
    g_gtend_cd_ring_ready_count = cnt;
    g_gtend_cd_ring_sectors_left = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int lzss_ring_next_sector(void)
{
    EnterCriticalSection();
    if (g_gtend_cd_ring_ready_count != 0) {
        g_gtend_cd_ring_ready_count--;
    }
    ExitCriticalSection();
    for (;;) {
        if (g_gtend_cd_ring_ready_count != 0) {
            return 0;
        }
        if (cd_is_idle() != 0) {
            if (g_gtend_cd_error_code == 4) {
                return -1;
            }
            cd_read_set_sector_cb(lzss_ring_sector_cb);
            cd_read_start(g_gtend_cd_read_lba);
        }
    }
}
#else
int lzss_ring_next_sector(void)
{
    int ready_count;
    int poll_status;
    int result;

    ready_count = g_gtend_cd_ring_ready_count;
    poll_status = 0;
    if (ready_count == 0) {
        do {
            poll_status = cd_is_idle();
        } while (poll_status == 0 && g_gtend_cd_ring_ready_count == 0);
        ready_count = g_gtend_cd_ring_ready_count;
    }
    if (ready_count != 0) {
        EnterCriticalSection();
        g_gtend_cd_ring_ready_count -= 1;
        ExitCriticalSection();
        if (poll_status != 0 && g_gtend_cd_ring_sectors_left != 0) {
            cd_read_start(g_gtend_cd_read_lba);
        }
        result = 0;
    } else {
        result = -1;
    }
    return result;
}
#endif
