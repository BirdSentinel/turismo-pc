void sound_play_sample();

void sound_play_stereo(int sample, int is_stereo)
{
    int v1;
    int v2;
    int v3;

    if (is_stereo == 0) {
        v1 = 0x4000;
        v3 = 0x40;
        v2 = sample;
    } else {
        sound_play_sample(sample, 0x4000, 0, 0);
        v2 = sample + 0x14;
        v1 = 0x4000;
        v3 = 0x7f;
    }
    sound_play_sample(v2, v1, v3, 0);
}
