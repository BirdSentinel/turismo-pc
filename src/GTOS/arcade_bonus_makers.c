/* Arcade bonus makers: how many of arcade entries 8 to 11 are unlocked. */
#include "arcade_bonus.h"

#include "arcade_unlock.h"

int arcade_bonus_maker_count(void)
{
    int count;
    int idx;

    count = 0;
    idx = 0;
    do {
        count = count + arcade_entry_unlocked(idx + 8);
        ++idx;
    } while ((unsigned char)(idx < 4) != 0);
    return count;
}
