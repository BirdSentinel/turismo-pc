#include <sys/types.h>
#include <stdio.h>
#include "menu_context.h"

extern char pulse_phase[1];
extern int blink_pattern;
extern char blink_phase[];
extern char blink_on;
extern int g_gtmain_menu_runner_ptr;
extern const char menu_escape_debug[20];
int menu_call_callback();
int menu_stack_pop();
void menu_set_fade_speed();
int menu_poll_pads();
void menu_slide_start();
void menu_step_slide_transition();
void kanji_disable();

/* One frame of the running menu: steps the slide and the blink phases, runs the top
   screen's update and acts on the stack action it returns. */
int menu_system_update(void)
{
    struct MenuContext *menu;
    unsigned char pulse;
    unsigned char blink;
    int phase;
    int slide;
    int result;
    int input;
    int depth;
    struct GTScreenDescriptor *screen;
    int action;
    int flags;
    unsigned short trig;
    int dir;
    int top;
    int resumed_depth;
    int pushed_depth;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    kanji_disable();
    menu_set_fade_speed(4);
    pulse = *(unsigned char *)pulse_phase;
    *pulse_phase = pulse + 1;
    if ((unsigned char)(pulse << 0x18 >> 0x18 < 0x10) == 0) {
        *pulse_phase = 0;
    }
    blink = *(unsigned char *)blink_phase;
    *(char *)blink_phase = blink + 1;
    if ((unsigned char)(blink << 0x18 >> 0x18 < 0x20) == 0) {
        *(char *)blink_phase = 0;
    }
    phase = *(char *)blink_phase;
    blink_on = (char)((unsigned int)blink_pattern >> phase & 1);
    slide = menu->slide;
    if (slide != 0) {
        menu_step_slide_transition();
    }
    if (menu_poll_pads() == 0) {
        result = 0;
        return result;
    }
    if ((unsigned char)((unsigned int)((unsigned char)menu->slide - 0x3) < 2) != 0) {
        menu->active[0] = 0;
        menu->active[1] = 0;
        input = 0;
    } else {
        input = 1;
        menu->active[0] = 1;
        menu->active[1] = 1;
    }
    depth = menu->depth;
    screen = menu->screens[depth];
    action = menu_call_callback(screen->update);
    if (input != 0) {
        switch (action) {
        case 0:
            flags = *(char *)&screen->flags;
            trig = menu->pad[0].trig;
            result = 1;
            if (flags != 1) {
                return result;
            }
            if ((trig & 8) == 0) {
                result = 1;
                return result;
            }
            menu->exiting = 1;
            break;
        case 6:
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_LEFT;
            menu_slide_start(dir);
            break;
        case 5:
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_RIGHT;
            menu_slide_start(dir);
            break;
        case 7:
            menu->exiting = 1;
            printf((int)menu_escape_debug);
            result = 1;
            return result;
        case 1:
            if (menu_stack_pop() < 0) {
                menu->exiting = 1;
            } else {
                top = menu->depth;
                menu_call_callback(menu->screens[top]->resume);
            }
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_DOWN;
            menu_slide_start(dir);
            break;
        case 2:
            if (menu_stack_pop() < 0) {
                menu->exiting = 1;
            }
            if (menu_stack_pop() < 0) {
                menu->exiting = 1;
            } else {
                resumed_depth = menu->depth;
                menu_call_callback(menu->screens[resumed_depth]->resume);
            }
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_DOWN;
            menu_slide_start(dir);
            break;
        case 3:
            pushed_depth = menu->depth;
            menu->leaving = screen;
            menu_call_callback(menu->screens[pushed_depth]->init);
            dir = MENU_SCREEN_SLIDE_UP;
            menu_slide_start(dir);
            break;
        }
    }
    result = 1;
    return result;
}
