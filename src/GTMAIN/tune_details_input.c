/* Tune details screen input: a button press closes the screen. */
#include "menu_input.h"

extern int g_gtmain_menu_runner_ptr;
void menu_bgm_poll(void);
void menu_play_sfx_gtmain(int);

int tune_details_input(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int result = 0;
    menu_bgm_poll();
    if (input->active != 0) {
        if ((input->pressed & 0xff0f) != 0) {
            menu_play_sfx_gtmain(2);
            result = 1;
        }
    }
    return result;
}
