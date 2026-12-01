#include "player_pad.h"

int key_repeat_step(KeyRepeat *kr, int active)
{
    int ret;
    int count;
    int delay;

    if (active == 0) {
        kr->count = 0;
        ret = 0;
    } else {
        ret = kr->repeat;
        count = kr->count;
        delay = kr->delay;
        count++;
        if (delay == count) {
            ret = -1;
        } else if (delay + ret == count) {
            count = delay;
            ret = -1;
        } else {
            ret = 0;
        }
        kr->count = count;
    }
    return ret;
}
