int ui_pulse_wave(int phase)
{
    int v1;

    v1 = 0xff - (phase & 0x1ff);
    if (v1 < 0) {
        v1 = 0 - v1;
    }
    return v1;
}
