/* The sound driver's start: the SPU initialised at full master volume and the driver's state
   cleared, with its tick rate set to 60. */
typedef unsigned short U16;
struct SpuRegs {
    U16 voice[24][8];
    U16 mvol_l;
    U16 mvol_r;
};
extern int sound_initialized;
extern struct {
    unsigned char last_voice;
    unsigned char reverb_configured;
    unsigned char dirty_rev;
    unsigned char unk_03;
    short rate;
    short scale; /* rate / 60, with 8 fractional bits */
    unsigned char voices[960];
} g_gtmain_spu_driver_state;

void SpuInit(void);
void spu_set_transfer_mode(int mode);
void *crt_memset(void *dst, int val, int n);
void sound_set_rate(int rate);

void sound_init(void)
{
    if (sound_initialized == 0) {
        volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
        SpuInit();
        spu->mvol_l = 0x3fff;
        spu->mvol_r = 0x3fff;
        spu_set_transfer_mode(0);
        crt_memset(&g_gtmain_spu_driver_state, 0, sizeof(g_gtmain_spu_driver_state));
        g_gtmain_spu_driver_state.last_voice = 23;
        sound_set_rate(60);
        sound_initialized = 1;
    }
}

void sound_set_rate(int rate)
{
    g_gtmain_spu_driver_state.rate = rate;
    g_gtmain_spu_driver_state.scale = (rate << 8) / 60;
}
