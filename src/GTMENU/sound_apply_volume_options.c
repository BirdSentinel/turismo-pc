/* Set the sequencer and sound-effect volumes from the saved 0-255 volume options. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern int bgm_volume;
extern int se_volume;
extern int option_bgm_volume;
extern int option_se_volume;
void gtmenu_seq_set_master_vol();

int sound_apply_volume_options(void)
{
    unsigned char v1;
    int v2;
    int v3;
    unsigned char v4;
    int v5;
    int v6;

    v1 = *(unsigned char *)&option_bgm_volume;
    v3 = (v1 << 0xe) - v1;
    gtmenu_seq_set_master_vol(((v1 << 0xe) - v1) / 0xff & 0xffff);
    v4 = *(unsigned char *)&option_se_volume;
    v5 = (v4 << 0xe) - v4;
    *(short *)&bgm_volume = 0x3fff;
    *(short *)&se_volume = (short)(((v4 << 0xe) - v4) / 0xff);
    v6 = v5 >> 0x1f;
    return v6;
}
#endif
