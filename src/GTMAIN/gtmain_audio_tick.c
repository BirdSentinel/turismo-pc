void sound_update();
void seq_update();
void gtmain_audio_tick(void)
{
    sound_update();
    seq_update();
}
