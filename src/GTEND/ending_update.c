#include "credits.h"

extern int credits_phase;
int ending_pad_read();
void ending_movie_update();
int pad_update();

/* The ending's per-frame update: feeds the movie, reads the pad; START skips to the fade-out. */
void ending_update(void)
{
    ending_movie_update();
    pad_update();
    if ((*(unsigned short *)(ending_pad_read() + 4) & 8) != 0) {
        credits_phase = CREDITS_FADE;
    }
}
