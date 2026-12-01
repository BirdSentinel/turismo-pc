extern unsigned char g_gtos_pad_cfg_dev_kind[];
extern char g_gtos_analog_calib_axis_mode;

int negcon_calib_enter(int a0, unsigned char *a1)
{
    register int v0 __asm__("$2");
    register int v1 __asm__("$3");
    register int b0 __asm__("$4");
    register int b1 __asm__("$3");
    if (g_gtos_pad_cfg_dev_kind[a0] != 2) {
        return 0;
    }
    v0 = a1[12];
    v1 = a1[13];
    __asm__("" : "=r"(v0) : "0"(v0));
    __asm__("" : "=r"(v1) : "0"(v1));
    b0 = v0 < 16;
    b1 = v1 < 16;
    __asm__("" : "=r"(b0) : "0"(b0));
    __asm__("" : "=r"(b1) : "0"(b1));
    v0 = a1[14];
    __asm__("" : "=r"(v0) : "0"(v0));
    __asm__("and %0, %1, %2" : "=r"(b1) : "r"(b0), "0"(b1));
    v0 = v0 < 16;
    b1 &= v0;
    if (b1 != 0) {
        return 0;
    }
    if (b0 == 0) {
        g_gtos_analog_calib_axis_mode = 0;
    } else {
        g_gtos_analog_calib_axis_mode = 2;
    }
    return 1;
}
