#include "gt_screen_descriptor.h"
#include "menu_input.h"
#include "result_menu.h"

/* Speed-test results screen update: turns the car, steps the timed reveal and,
   on a button press, goes to name entry for a ranked result. */
extern struct GTScreenDescriptor name_entry_screen;
extern char g_gtmain_menu_exit_screen_desc[];
extern int g_gtmain_menu_runner_ptr;
void result_spin_car(void);
void result_animate(void);
int menu_stack_push(int);
void menu_play_sfx_gtmain(int);
void menu_bgm_poll(void);

int speed_test_result_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int result = 0;
    struct ResultMenu *menu;
    short step;
    int next;

    result_spin_car();
    menu_bgm_poll();
    menu = &RESULT_MENU;
    step = menu->timer - 54;
    switch (step) {
    case 36:
        menu_play_sfx_gtmain(1);
        menu->lap_slide = 6;
        menu->laps_shown++;
        menu->timer++;
        break;
    case 12:
        menu_play_sfx_gtmain(1);
        menu->total_slide = 6;
        menu->timer++;
        break;
    case 49:
        if (input->pressed & 0xff0f) {
            menu_play_sfx_gtmain(4);
            next = (int)g_gtmain_menu_exit_screen_desc;
            if (menu->rank >= 0) {
                next = (int)&name_entry_screen;
            }
            menu_stack_push(next);
            result = 3;
        }
        break;
    case 0:
    case 24:
        menu_play_sfx_gtmain(1);
        /* fall through */
    default:
        menu->timer++;
        break;
    }
    result_animate();
    return result;
}
