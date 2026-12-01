/* Sound's per-frame callback: steps the voices, then the sequencer. */
void gtos_voice_tick();
void seq_tick();

void sound_vsync(void)
{
    gtos_voice_tick();
    seq_tick();
}
