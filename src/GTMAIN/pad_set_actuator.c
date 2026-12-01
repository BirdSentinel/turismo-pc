extern char g_gtmain_pad_driver_state[];

void pad_set_actuator(int a0, char a1, char a2)
{
    char *base = g_gtmain_pad_driver_state;
    char *p = (a0 << 3) + base;
    p[0x13] = a1;
    p[0x14] = a2;
    p[0x12] = 1;
}
