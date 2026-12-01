#include "machine_get.h"
extern char g_gtmain_license_session_screen[];
extern struct GTScreenDescriptor g_gtmain_license_award_screen;
extern char g_gtmain_license_name_entry_screen[];
extern char *g_gtmain_menu_runner_ptr;
extern char g_gtmain_quick_menu_state[];
int menu_stack_push();
void menu_play_sfx_gtmain();
void step_title_animation();
void menu_bgm_poll();
void spin_object_update();

asm("\t.extern\tg_gtmain_license_session_screen, 28\n\t.extern\tg_gtmain_license_name_entry_screen, 28\n\t.extern\tg_gtmain_license_award_screen, 28\n");

int license_result_update(void)
{
    char *pad = g_gtmain_menu_runner_ptr;
    char *base;
    int ret;
    char *msg;

    menu_bgm_poll();
    base = g_gtmain_quick_menu_state;
    spin_object_update(base + 60, 1);
    ret = 0;
    if (*pad != 0) {
        step_title_animation();
        switch (*(unsigned short *)(g_gtmain_quick_menu_state + 38)) {
        case 30:
            menu_play_sfx_gtmain(1);
            *(short *)(g_gtmain_quick_menu_state + 46) = 8;
            *(short *)(g_gtmain_quick_menu_state + 38) = *(unsigned short *)(g_gtmain_quick_menu_state + 38) + 1;
            break;
        case 60:
            *(short *)(g_gtmain_quick_menu_state + 38) = *(unsigned short *)(g_gtmain_quick_menu_state + 38) + 1;
            break;
        case 90:
            if ((*(unsigned short *)(pad + 6) & 0xff0f) != 0) {
                msg = g_gtmain_license_session_screen;
                if (*(g_gtmain_quick_menu_state + 5) >= 0) {
                    msg = g_gtmain_license_name_entry_screen;
                } else if (*(unsigned char *)(g_gtmain_quick_menu_state + 10) & 1) {
                    msg = (char *)&g_gtmain_license_award_screen;
                } else if (*(unsigned char *)(g_gtmain_quick_menu_state + 10) & 4) {
                    msg = (char *)&machine_get_screen;
                }
                menu_stack_push(msg);
                ret = 3;
                menu_play_sfx_gtmain(4);
            }
            break;
        default:
            *(unsigned short *)(base + 38) += 1;
            break;
        }
    }
    return ret;
}
