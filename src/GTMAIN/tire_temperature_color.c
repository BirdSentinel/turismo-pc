int tire_temperature_color(int temperature)
{
    int v1;
    int v2;

    v1 = temperature << 2;
    if ((unsigned char)(v1 < -255) != 0) {
        v2 = 0;
    } else {
        if (v1 < 0) {
            v2 = (v1 + 0xff & 0xff) << 8 | (0 - v1 & 0xff) << 0x10;
        } else if ((unsigned char)(v1 < 0x100) == 0) {
            v2 = (v1 & 0xfc ^ 0xff) << 8 | 0xff;
        } else {
            v2 = v1 & 0xff | 0xff00;
        }
    }
    return v2;
}
