/* The car's lift height on the jack by its timer, in frames: 0 for the first half second, 1228
   until four and a half seconds, then lowered to 0 over the next half second. */
extern volatile int frame_rate;

/* *phase gets 0, 2 or 1 for those three spans. */
int pit_jack_lift_height(int timer, int *phase)
{
    int rate, height;

    rate = frame_rate;
    if (timer >= (rate << 2) + rate - rate / 2) {
        int rate;

        *phase = 1;
        rate = frame_rate;
        return ((rate << 2) + rate - timer) * 1228 / (rate / 2);
    } else {
        int rate;

        rate = frame_rate;
        if (timer < rate / 2) {
            *phase = 0;
            height = 0;
        } else {
            *phase = 2;
            height = 1228;
        }
        return height;
    }
}
