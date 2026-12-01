typedef struct {
    unsigned char delay;
    unsigned char interval;
    unsigned short count;
} RepeatState;

int pad_repeat_step(RepeatState *state, int pressed)
{
    int ret;
    int count;
    int delay;

    if (pressed == 0) {
        state->count = 0;
        ret = 0;
    } else {
        ret = state->interval;
        delay = state->delay;
        count = state->count;
        count++;
        if (delay == count) {
            ret = -1;
        } else if (delay + ret == count) {
            count = delay;
            ret = -1;
        } else {
            ret = 0;
        }
        state->count = count;
    }
    return ret;
}
