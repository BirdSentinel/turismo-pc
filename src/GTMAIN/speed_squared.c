/* Square of a speed, scaled as the aero routines scale it; nothing calls it. */
static int aero_speed_squared(int speed)
{
    int v;
    int sq;

    if (speed < 0) {
        v = 0 - speed;
    } else {
        v = speed;
    }
    v = v >> 5;
    sq = v * v;
    if (sq < 0) {
        sq += 0xfff;
    }
    return sq >> 0xc;
}
