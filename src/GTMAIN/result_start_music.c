#include "result_menu.h"

/* Results screens: starts the results music, track 16 or 18 by mode, new
   record and rank. */
void menu_bgm_play(int);

void result_start_music(int mode)
{
    struct ResultMenu *menu = &RESULT_MENU;
    int track = 18;

    switch (mode) {
    case 0: case 1: case 5: case 6: case 7: case 8:
        if (menu->new_record == 0)
            track = 16;
        break;
    case 3: case 4:
        if (menu->rank < 0)
            track = 16;
        break;
    }
    menu_bgm_play(track);
}
