#include "arcade_unlock.h"

static int count_unlocked_bonus_tracks(void)
{
    int v1;
    int v2;

    v1 = 0;
    v2 = 0;
    do {
        v1 = v1 + arcade_entry_unlocked(v2 + 8);
        ++v2;
    } while ((unsigned char)(v2 < 4) != 0);
    return v1;
}
