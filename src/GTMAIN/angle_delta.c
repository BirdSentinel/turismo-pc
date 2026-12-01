/* Signed angular difference. */
#include "angle_delta.h"

int wrap_angle(int);

int angle_delta(int angle, int reference)
{
    int delta = wrap_angle(angle) - wrap_angle(reference);

    if (delta >= 2048) {
        delta -= 4096;
    } else if (delta < -2048) {
        delta += 4096;
    }
    return delta;
}
