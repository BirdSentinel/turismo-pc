extern unsigned char g_gtmenu_cd_mode_param[];
void CdControl();
void VSync();

void model_lod_square_dists(unsigned char mode_bits)
{
    unsigned char old = g_gtmenu_cd_mode_param[0];

    g_gtmenu_cd_mode_param[0] = mode_bits;
    if ((old ^ mode_bits) & 0x80) {
        CdControl(0xe, g_gtmenu_cd_mode_param, 0);
        VSync(0);
        VSync(3);
    }
}
