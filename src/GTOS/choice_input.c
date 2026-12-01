void play_sfx_sample(int, int, int, int);

int choice_input_gtos(signed char *a0, unsigned short *a1)
{
    int r = -1;
    if (a0[13] <= 0) {
        unsigned int m = a1[2] | a1[4];
        if (m & 0x80) {
            play_sfx_sample(0, 16384, 64, 0);
            a0[12] = 0;
        }
        if (m & 0x20) {
            play_sfx_sample(0, 16384, 64, 0);
            a0[12] = 1;
        }
        if (a1[2] & 0x6000) {
            r = a0[12];
        }
        if (a1[2] & 0x9000) {
            r = -2;
        }
    }
    return r;
}
