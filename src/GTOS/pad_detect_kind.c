extern unsigned char *g_gtos_pad_cfg_raw_bufs[];
extern unsigned char g_gtos_pad_cfg_dev_kind[];

void pad_detect_kind(unsigned char *a0, int a1)
{
    g_gtos_pad_cfg_raw_bufs[a1] = a0;
    if (a0[0] != 0) {
        g_gtos_pad_cfg_dev_kind[a1] = 3;
        return;
    }
    switch (a0[1] & 0xf0) {
    case 0x20:
        g_gtos_pad_cfg_dev_kind[a1] = 2;
        break;
    case 0x40:
        g_gtos_pad_cfg_dev_kind[a1] = 0;
        break;
    case 0x50:
        g_gtos_pad_cfg_dev_kind[a1] = 1;
        break;
    case 0x70:
        g_gtos_pad_cfg_dev_kind[a1] = 1;
        break;
    default:
        g_gtos_pad_cfg_dev_kind[a1] = 3;
        break;
    }
}
