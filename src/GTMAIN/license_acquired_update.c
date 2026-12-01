/* Licence-acquired screen: steps its timer and title, and after 90 frames a button press leaves it. */
#include "machine_get.h"
#include "menu_input.h"
#include "license_acquired.h"

extern char g_gtmain_license_session_screen[];
extern int g_gtmain_menu_runner_ptr;
extern char g_gtmain_quick_menu_state[];
int menu_stack_push();
void menu_play_sfx_gtmain();
void step_title_animation();
void menu_bgm_poll();
void spin_object_update();

int license_acquired_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    struct LicenseAcquiredState *state;
    int result;
    char *next;

    menu_bgm_poll();
    state = (struct LicenseAcquiredState *)g_gtmain_quick_menu_state;
    spin_object_update(state->spin_object, 0);
    result = 0;
    if (input->active) {
        step_title_animation();
        switch (state->timer) {
        case 30:
            menu_play_sfx_gtmain(1);
            state->title_anim_countdown = 8;
            state->timer++;
            break;
        case 60:
            state->timer++;
            break;
        case 90:
            if (input->pressed & 0xff0f) {
                next = (char *)&machine_get_screen;
                if (!(state->flags & 4)) {
                    next = g_gtmain_license_session_screen;
                }
                result = 3;
                menu_stack_push(next);
                menu_play_sfx_gtmain(4);
            }
            break;
        default:
            state->timer++;
            break;
        }
    }
    return result;
}
