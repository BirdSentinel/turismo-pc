void voice_set_reverb();

void engine_reverb_on(int eng)
{
    voice_set_reverb(eng + 0x10, 1);
    voice_set_reverb(eng + 0x1c, 1);
}
