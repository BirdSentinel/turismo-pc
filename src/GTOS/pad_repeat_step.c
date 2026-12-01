typedef struct {
    unsigned char delay;
    unsigned char rate;
    unsigned short count;
} RepeatTimer;

int pad_repeat_step(RepeatTimer *timer, int active)
{
    int ret;
    int delay;
    int count;

    if (active == 0) {
        timer->count = 0;
        ret = 0;
    } else {
        ret = timer->rate;
        count = timer->count;
        delay = timer->delay;
        count++;
        if (delay == count) {
            ret = -1;
        } else if (delay + ret == count) {
            count = delay;
            ret = -1;
        } else {
            ret = 0;
        }
        timer->count = count;
    }
    return ret;
}
