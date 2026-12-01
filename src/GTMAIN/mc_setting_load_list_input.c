#include "menu_scroll.h"
#include <sys/types.h>
#include <stdio.h>
extern char g_gtmain_mc_setting_list_cursor[];
extern int g_gtmain_setting_list_items_ptr;
extern int g_gtmain_setting_list_flags_ptr;
void menu_play_sfx_gtmain(int);
void scroll_menu_set_selected_gtmain();

struct SettingListPadInput {
    unsigned short lead_padding[2];
    unsigned short buttons;
    unsigned short before_repeat_padding;
    unsigned short repeat;
};
struct SelectionItem {
    int unk0;
    int value;
};

int mc_setting_load_list_input(struct SettingListPadInput *input)
{
    int index = -1;
    unsigned int buttons = input->buttons | input->repeat;
    char *p = g_gtmain_mc_setting_list_cursor;
    int current = *p;
    int result = -1;
    int kind;

    if (buttons & 0x100) {
        menu_play_sfx_gtmain(0);
        scroll_menu_set_selected_gtmain((int)(p - 1), current - 10);
    } else if (buttons & 0x200) {
        menu_play_sfx_gtmain(0);
        scroll_menu_set_selected_gtmain((int)(p - 1), current + 10);
    } else {
        index = scroll_menu_input((struct ScrollMenu *)(p - 1), (unsigned short *)(input));
    }
    if (index == -2) {
        result = -2;
    } else if (index != -1) {
        kind = ((char *)g_gtmain_setting_list_flags_ptr)[index];
        if (kind == 0) {
            result = ((struct SelectionItem *)g_gtmain_setting_list_items_ptr)[index].value;
        } else if (kind == 2) {
            result = 120;
        } else {
            menu_play_sfx_gtmain(6);
        }
        printf("select %d\n", result);
    }
    return result;
}
#ifdef VERSION_US
asm("\t.globl\tsetting_load_list_input_us\nsetting_load_list_input_us = mc_setting_load_list_input\n");
#endif
#ifdef VERSION_EU
asm("\t.globl\tsetting_load_list_input_eu\nsetting_load_list_input_eu = mc_setting_load_list_input\n");
#endif
