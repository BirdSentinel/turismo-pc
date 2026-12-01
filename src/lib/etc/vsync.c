/*
 * Waiting for vertical blank, and the vertical and horizontal blank counts.
 */
#include <sys/types.h>
#include <stdio.h>
#include <kernel.h>
#include <libapi.h>
#include <libetc.h>
#include "etc_int.h"

static void v_wait(long target_vcount, long timeout);

/* "Ps", a byte that differs by library, then five more; nothing reads them */
#if SDK_RELEASE >= 420
static long etc_id[2] = {0x21067350, 0x004238ad};
#elif SDK_RELEASE >= 410
static long etc_id[2] = {0x19067350, 0x00415db3};
#elif SDK_RELEASE >= 370
static long etc_id[2] = {0x0c067350, 0x00379bda};
#else
static long etc_id[2] = {0x0a067350, 0x1036d51a};
#endif
static volatile u_long *gp1 = (volatile u_long *)GPU_STATUS_ADDR;
static volatile u_long *t1_count = (volatile u_long *)RCNT1_COUNT_ADDR;
#if SDK_RELEASE >= 410
volatile long Hcount = 0;
#else
long Hcount = 0;
#endif

int VSync(int mode)
{
    static long pre_vcount = 0;
    /* this first read is not used */
    u_long status = *gp1;
#if SDK_RELEASE >= 410
    volatile u_long cur;
    long hcount;

    do {
        cur = *t1_count;
    } while (cur != *t1_count);
    hcount = (cur - Hcount) & 0xffff;
#else
    long hcount = (*t1_count - Hcount) & 0xffff;
#endif

    if (mode < 0) {
        return Vcount;
    }
    if (mode == 1) {
        return hcount;
    }
    v_wait(mode > 0 ? pre_vcount + (mode - 1) : pre_vcount, mode > 0 ? mode - 1 : 0);
    status = *gp1;
    v_wait(Vcount + 1, 1);
    if (status & 0x00400000) {
        while (!((status ^ *gp1) & GPUSTAT_INTERLACE_FIELD)) {
        }
    }
    pre_vcount = Vcount;
#if SDK_RELEASE >= 410
    do {
        Hcount = *t1_count;
    } while (Hcount != *t1_count);
#else
    Hcount = *t1_count;
#endif
    return hcount;
}

static void v_wait(long target_vcount, long timeout)
{
    volatile long left;

    left = timeout << 15;
    while (Vcount < target_vcount) {
        if (--left == -1) {
            puts("VSync: timeout\n");
            ChangeClearPAD(0);
            ChangeClearRCnt(RCNT_VBLANK, 0);
            return;
        }
    }
}
