/* Clear-information screen entry: lists the Arcade Mode Ending Movie and GT Hi-Fi items
   that the arcade results have unlocked. */
#include "clear_information.h"

#include "arcade_bonus.h"

extern char clear_information_selection[];
extern char clear_information_count[];

int clear_information_enter(void)
{
    clear_information_selection[0] = -1;
    clear_information_count[0] = 0;
    if (arcade_ending_unlocked() == 1) {
        clear_information_selection[0] = 0;
        clear_information_count[0] = 1;
    }
    if (arcade_hifi_unlocked() == 1) {
        clear_information_selection[0] = 1;
        clear_information_count[0] = 2;
    }
    return 0;
}
