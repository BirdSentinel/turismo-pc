/* Sound's per-frame callback: steps the voices, then the sequencer. */
void spu_tick_voices();
void gtmenu_seq_tick();
void gtmenu_sound_vsync(void)
{
    spu_tick_voices();
    gtmenu_seq_tick();
}
