#include "menu_input.h"
#include "result_menu.h"

/* VS results screen update: turns the car, steps the timed reveal and, once it
   is shown, leaves for the next screen on a button press. */
extern char g_gtmain_menu_exit_screen_desc[];
extern int g_gtmain_menu_runner_ptr;
void result_spin_car(void);
void result_animate(void);
int menu_stack_push(int);
void menu_play_sfx_gtmain(int);
void menu_bgm_poll(void);
void scroll_menu_clamp_window(struct ScrollMenu *);

asm("\t.comm\tg_gtmain_menu_work_area, 0x1f000\n");
extern char g_gtmain_menu_work_area[0x1f000];

int vs_result_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int result = 0;
    struct ResultMenu *menu;
    unsigned short timer;

    result_spin_car();
    menu_bgm_poll();
    menu = &RESULT_MENU;
    switch (RESULT_MENU.timer) {
    case 112:
        menu_play_sfx_gtmain(1);
        timer = RESULT_MENU.timer;
        menu->total_slide = 6;
        RESULT_MENU.timer = timer + 1;
        break;
    case 118:
        scroll_menu_clamp_window(&menu->scroll);
        if ((input->pressed & 0xff0f) != 0) {
            menu_play_sfx_gtmain(4);
            result = 3;
            menu_stack_push((int)g_gtmain_menu_exit_screen_desc);
        }
        break;
    case 100:
        menu_play_sfx_gtmain(1);
    default:
        menu->timer++;
        break;
    }
    result_animate();
    return result;
}
