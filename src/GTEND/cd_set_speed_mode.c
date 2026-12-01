extern unsigned char g_gtend_cd_mode_param[];
void CdControl();
void VSync();

void cd_set_speed_mode(unsigned char mode)
{
    unsigned char old = g_gtend_cd_mode_param[0];

    g_gtend_cd_mode_param[0] = mode;
    if ((old ^ mode) & 0x80) {
        CdControl(0xe, g_gtend_cd_mode_param, 0);
        VSync(0);
        VSync(3);
    }
}
