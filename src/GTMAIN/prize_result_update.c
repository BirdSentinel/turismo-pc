#include "machine_get.h"

extern struct GTScreenDescriptor g_gtmain_championship_congrats_screen;
extern char g_gtmain_menu_exit_screen_desc[];
extern int g_gtmain_menu_runner_ptr;
extern char g_gtmain_menu_work_area[];
int menu_stack_push();
void menu_play_sfx_gtmain();
void menu_bgm_poll();

struct PadInput {
    char valid;
    char pad[3];
    unsigned short held;
    unsigned short pressed;
};

struct MenuState {
    unsigned char flags;
    int remaining;
    char pad[12];
    int decrement;
    short frames;
    char after_frames_padding[2];
    char text[42];
    short phase;
    unsigned char tick;
};
#define MENU (*(struct MenuState *)g_gtmain_menu_work_area)

asm("\t.extern\tg_gtmain_championship_congrats_screen, 28\n\t.extern\tg_gtmain_menu_work_area, 126976\n");

int prize_result_update(void)
{
    struct PadInput *pad = (struct PadInput *)g_gtmain_menu_runner_ptr;
    struct MenuState *menu;
    int result = 0;
    int step = 1;
    int decrement;
    unsigned char flags;
    char *text;

    menu_bgm_poll();
    menu = &MENU;
    if (pad->valid) {
        switch (MENU.phase) {
        case 130:
            MENU.remaining -= MENU.decrement;
            if (MENU.remaining < 0) {
                MENU.remaining = 0;
                MENU.phase++;
                menu_play_sfx_gtmain(33);
            } else {
                menu_play_sfx_gtmain((MENU.tick & 1) + 31);
                MENU.frames++;
                if (pad->held & 0x6000) {
                    step = 50;
                }
                if (MENU.frames >= 11) {
                    MENU.frames = 0;
                    MENU.decrement += step;
                }
                if (pad->pressed & 0x9000) {
                    MENU.remaining = MENU.decrement - 1;
                }
            }
            break;
        case 54:
        case 66:
        case 78:
        case 90:
            menu_play_sfx_gtmain(1);
            menu->phase++;
            break;
        case 170:
            if (pad->pressed & 0xff0f) {
                flags = menu->flags;
                if (flags & 1) {
                    text = (char *)&g_gtmain_championship_congrats_screen;
                } else if (flags & 2) {
                    machine_get_setup((MachineGetState *)menu->text, 0, (struct GTScreenDescriptor *)g_gtmain_menu_exit_screen_desc, 17, 0);
                    text = (char *)&machine_get_screen;
                } else {
                    text = g_gtmain_menu_exit_screen_desc;
                }
                result = 3;
                menu_stack_push(text);
                menu_play_sfx_gtmain(4);
            }
            break;
        default:
            menu->phase++;
            break;
        }
    }
    menu->tick++;
    if (menu->tick >= 4) {
        menu->tick = 0;
    }
    return result;
}
