/* Start the sound driver and sequencer, then apply the saved volume options. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern int bgm_current;
int sound_apply_volume_options();
void gtmenu_sound_clear();
int spu_set_tick_rate_gtmenu();
void gtmenu_seq_set_rate();
void gtmenu_seq_driver_init();
int spu_set_reverb_preset();
void spu_set_reverb_enable();
void spu_set_reverb_vol();

void gtmenu_sound_init(void)
{
    gtmenu_sound_clear();
    gtmenu_seq_driver_init();
    spu_set_reverb_preset(4);
    spu_set_reverb_enable(1);
    spu_set_reverb_vol(0x1520, 0x1520);
#ifdef VERSION_EU
    spu_set_tick_rate_gtmenu(50);
    gtmenu_seq_set_rate(50);
#else
    spu_set_tick_rate_gtmenu(60);
    gtmenu_seq_set_rate(60);
#endif
    bgm_current = -1;
    sound_apply_volume_options();
}
#endif
