#include "spu_voice.h"

typedef unsigned short U16;
struct SpuRegs {
    U16 pad[0xc0];
    U16 mvol_l;
    U16 mvol_r;
};
extern int g_gtmenu_spu_driver_ready;

void SpuInit(void);
void spu_set_transfer_mode(int mode);
void *crt_memset(void *dst, int val, int n);
void spu_set_tick_rate_gtmenu(int rate);

void spu_driver_init(void)
{
    if (g_gtmenu_spu_driver_ready == 0) {
        volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
        SpuInit();
        spu->mvol_l = 0x3fff;
        spu->mvol_r = 0x3fff;
        spu_set_transfer_mode(0);
        crt_memset(&g_gtmenu_spu_voice_state, 0, sizeof(g_gtmenu_spu_voice_state));
        g_gtmenu_spu_voice_state.last_voice = 23;
        spu_set_tick_rate_gtmenu(60);
        g_gtmenu_spu_driver_ready = 1;
    }
}

void spu_set_tick_rate_gtmenu(int rate)
{
    g_gtmenu_spu_voice_state.rate = rate;
    g_gtmenu_spu_voice_state.scale = (rate << 8) / 60;
}
