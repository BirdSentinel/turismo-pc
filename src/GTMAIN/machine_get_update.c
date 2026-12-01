#include "machine_get.h"

struct PadInput {
    char valid;
    char pad[3];
    unsigned short held;
    unsigned short pressed;
};

extern int g_gtmain_menu_runner_ptr;
int menu_stack_push();
void menu_play_sfx_gtmain();
void menu_bgm_stop();
void menu_bgm_poll();

int machine_get_update(void)
{
    struct PadInput *pad;
    MachineGetState **state;
    int result;

    pad = (struct PadInput *)g_gtmain_menu_runner_ptr;
    menu_bgm_poll();
    result = 0;
    if (pad->valid != 0) {
        state = &machine_get_state;
        (*state)->flash++;
        (*state)->flash &= 1;
        if ((*state)->frames == 60) {
            if ((pad->pressed & 0xff0f) != 0) {
                menu_play_sfx_gtmain(4);
                menu_stack_push((*state)->next_screen);
                result = 3;
                if ((*state)->stop_music != 0) {
                    menu_bgm_stop();
                }
            }
        } else {
            (*state)->frames++;
        }
    }
    return result;
}
