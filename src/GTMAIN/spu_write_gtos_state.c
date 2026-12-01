#include <sys/types.h>
#include <libspu.h>
extern int g_gtmain_vsync_tick_count;
int compute_edc_checksum();
int spu_set_transfer_addr();
void spu_set_transfer_mode();

#include "psx_hw.h"

#if defined(VERSION_US)
extern int g_gtmain_us_vsync_tick_count;
#define TICK_COUNT g_gtmain_us_vsync_tick_count
#elif defined(VERSION_EU)
extern int g_gtmain_eu_vsync_tick_count;
#define TICK_COUNT g_gtmain_eu_vsync_tick_count
#else
#define TICK_COUNT g_gtmain_vsync_tick_count
#endif
int compute_edc_checksum(const void *, unsigned int);

#if defined(VERSION_US) || defined(VERSION_EU)
#define SAVE_MAGIC 0x47546f73
#define CHECKSUM_OFFSET 0xb398
#else
#define SAVE_MAGIC 0x47544f53
#define CHECKSUM_OFFSET 0xb394
#endif

#ifdef VERSION_EU
#define TICKS_PER_SECOND 50
#else
#define TICKS_PER_SECOND 60
#endif

void spu_write_gtos_state(int state_buf)
{
    int i;
    int elapsed = TICK_COUNT / TICKS_PER_SECOND;
    int total = *(int *)(state_buf + 0x40);
    *(int *)state_buf = SAVE_MAGIC;
    *(int *)(state_buf + 0x40) = elapsed + total;
    *(int *)(state_buf + CHECKSUM_OFFSET) = compute_edc_checksum((void *)state_buf, CHECKSUM_OFFSET);
    i = 0;
    do {
        short *voice = (volatile short *)(SPU_REG_BASE + (i * SPU_VREG_COUNT * sizeof(short)));
        ++i;
        voice[SPU_VREG_VOL_R] = 0;
        voice[SPU_VREG_VOL_L] = 0;
    } while (i < SPU_VOICE_COUNT);
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(0);
    SpuWrite((unsigned char *)state_buf, 0xb3c0);
    SpuIsTransferCompleted(1);
}
