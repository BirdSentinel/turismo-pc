#include "keyboard_input.h"
#include "machine_get.h"
#include "result_menu.h"

/* Name-entry screen after a results screen: the keyboard update, which on
   confirming writes the name into the new records, and its drawing. */
KbState name_entry_keyboard = { 0, 0, { 0, 0 }, 0, 0xffff, 3, 0, 0 };
void keyboard_draw();

#include <stdio.h>

extern char g_gtmain_menu_exit_screen_desc[];
extern int g_gtmain_menu_runner_ptr;
extern char g_gtmain_player_name_entry_buf[];

int menu_stack_push(int);
void menu_play_sfx_gtmain(int);
void menu_bgm_poll();
char *crt_strcpy();

int name_entry_update(void)
{
    char *pad = (char *)g_gtmain_menu_runner_ptr;
    struct ResultMenu *menu = &RESULT_MENU;
    int ret = 0;
    int save_last = 0;

    menu_bgm_poll();
    if (*pad != 0) {
        switch (keyboard_input(&name_entry_keyboard, (unsigned short *)(pad + 2))) {
        case 0:
            switch (menu->mode) {
            case 0:
                if (menu->new_record & 1) {
                    crt_strcpy(menu->lap_records, menu->name);
                    printf("new lap <%s>\n", menu->lap_records);
                }
                if (menu->new_record & 2) {
                    crt_strcpy(menu->total_records, menu->name);
                    printf("new total <%s>\n", menu->total_records);
                }
                break;
            case 5:
            case 7:
            case 8:
                if (menu->new_record & 1) {
                    crt_strcpy(menu->lap_records, menu->name);
                    printf("new lap <%s>\n", menu->lap_records);
                }
                if (menu->new_record & 2) {
                    crt_strcpy(menu->total_records, menu->name);
                    printf("new total <%s>\n", menu->total_records);
                }
                save_last = 1;
                break;
            case 1:
            case 6:
                if (menu->new_record & 1) {
                    crt_strcpy(menu->lap_records, menu->name);
                    printf("lap name <%s>\n", menu->lap_records);
                }
                if (menu->rank >= 0) {
                    crt_strcpy(menu->total_records + menu->rank * 20, menu->name);
                    printf("new total <%s>\n", menu->total_records + menu->rank * 20);
                }
                break;
            case 3:
            case 4:
                if (menu->rank >= 0) {
                    crt_strcpy(menu->lap_records + menu->rank * 28, menu->name);
                    printf("drug name %d <%s><%s>\n", menu->rank, menu->name, menu->lap_records + menu->rank * 28);
                }
                save_last = 1;
                break;
            default:
                printf("????? unknown game mode.\n");
                break;
            }
            if (save_last != 0) {
                crt_strcpy(g_gtmain_player_name_entry_buf, menu->name);
            }
            menu_play_sfx_gtmain(4);
            if (menu->give_machine != 0) {
                machine_get_setup(&menu->machine_get, 1, (struct GTScreenDescriptor *)g_gtmain_menu_exit_screen_desc, 17, 1);
                menu_stack_push((int)&machine_get_screen);
            } else {
                menu_stack_push((int)g_gtmain_menu_exit_screen_desc);
            }
            ret = 3;
            break;
        case -2:
            menu_play_sfx_gtmain(6);
            break;
        case -1:
            break;
        }
    }
    return ret;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
int name_entry_draw(int ot, int x, int y, int fb_y, int brightness)
{
    int kb_x;

    kb_x = x + 0x20;
    keyboard_draw(ot, (int)&name_entry_keyboard, kb_x, y + 0x38, brightness);
    return 0;
}
#endif

#ifdef VERSION_EU
asm("\t.globl g_gtmain_eu_name_entry_kbd\ng_gtmain_eu_name_entry_kbd = name_entry_keyboard\n");
#endif

#ifdef VERSION_US
asm("\t.globl g_gtmain_us_name_entry_kbd\ng_gtmain_us_name_entry_kbd = name_entry_keyboard\n");
#endif
