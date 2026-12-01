typedef unsigned short U16;
struct SpuRegs {
    U16 pad[0xc0];
    U16 mvol_l;
    U16 mvol_r;
};
extern int g_gtend_spu_driver_ready;
extern struct {
    unsigned char num_voices;
    unsigned char pad0[3];
    short rate;
    short scale;
    unsigned char pad[960];
} g_gtend_spu_voice_mgr;

void SpuInit(void);
void spu_set_transfer_mode(int mode);
void *crt_memset(void *dst, int val, int n);
void sound_driver_set_rate_gtend(int rate);

void sound_driver_init(void)
{
    if (g_gtend_spu_driver_ready == 0) {
        volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
        SpuInit();
        spu->mvol_l = 0x3fff;
        spu->mvol_r = 0x3fff;
        spu_set_transfer_mode(0);
        crt_memset(&g_gtend_spu_voice_mgr, 0, sizeof(g_gtend_spu_voice_mgr));
        g_gtend_spu_voice_mgr.num_voices = 23;
        sound_driver_set_rate_gtend(60);
        g_gtend_spu_driver_ready = 1;
    }
}

void sound_driver_set_rate_gtend(int rate)
{
    g_gtend_spu_voice_mgr.rate = rate;
    g_gtend_spu_voice_mgr.scale = (rate << 8) / 60;
}
