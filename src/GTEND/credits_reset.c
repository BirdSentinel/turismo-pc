/* Starts the credits roll at its top, with no fade and the hold after the last
   line set to its full length. */
#include "credits.h"

extern int credits_first;
extern int credits_scroll;
extern int credits_hold;
extern int credits_fade;
extern int credits_phase;

void credits_reset(void)
{
    credits_scroll = 0;
    credits_phase = CREDITS_SCROLL;
    credits_first = 0;
    credits_fade = 0;
#if defined(VERSION_EU)
    credits_hold = 75;
#elif defined(VERSION_US)
    credits_hold = 90;
#else
    credits_hold = 150;
#endif
}
