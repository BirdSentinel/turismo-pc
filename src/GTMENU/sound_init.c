extern int bgm_current;
extern int bgm_volume;
extern int se_volume;
void gtmenu_sound_clear(void);
void spu_set_tick_rate_gtmenu(int rate);
void gtmenu_seq_driver_init(void);
void gtmenu_seq_set_rate(int rate);
int spu_set_reverb_preset(int mode, ...);
void spu_set_reverb_enable(int on);
void spu_set_reverb_vol(int l, int r);

void gtmenu_sound_init(void)
{
    gtmenu_sound_clear();
    gtmenu_seq_driver_init();
    spu_set_reverb_preset(4);
    spu_set_reverb_enable(1);
    spu_set_reverb_vol(0x1520, 0x1520);
    spu_set_tick_rate_gtmenu(0x3c);
    gtmenu_seq_set_rate(0x3c);
    bgm_current = -1;
    *(short *)&bgm_volume = 0x3fff;
    *(short *)&se_volume = 0x3fff;
}
