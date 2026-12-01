#include "menu_scroll.h"
#include <sys/types.h>
#include <stdio.h>

extern char g_gtmain_mc_replay_list_menu[];
extern char g_gtmain_mc_replay_list_cursor[];
extern int g_gtmain_replay_list_items_ptr;
extern int g_gtmain_replay_list_delete_active;
extern int g_gtmain_replay_list_delete_pulse;
extern int g_gtmain_replay_list_normal_select;
extern int g_gtmain_replay_list_dim_slots;
extern char g_gtmain_replay_list_delete_timer[];
extern int g_gtmain_replay_list_selected_idx;
void menu_play_sfx_gtmain();
int mc_build_replay_list();
void mc_replay_entry_delete();
extern int g_gtmain_replay_title_edited_flag;


int mc_replay_save_input(unsigned short *input, int replay_file, int replay_size)
{
    int result = -1;
    int index;
    unsigned int type;
    int sound;

    if ((*(unsigned char *)g_gtmain_replay_list_delete_timer) != 0) {
        result = -3;
        if (--(*(unsigned char *)g_gtmain_replay_list_delete_timer) == 0) {
            printf("delete<%d>\n", g_gtmain_mc_replay_list_cursor[0]);
            mc_replay_entry_delete(replay_file, g_gtmain_mc_replay_list_cursor[0]);
            mc_build_replay_list(replay_file, replay_size, 0, 0, 0, 0);
            (*(char *)&g_gtmain_replay_list_delete_active) = 1;
            (*(char *)&g_gtmain_replay_list_delete_pulse) = 1;
            (*(char *)&g_gtmain_replay_list_dim_slots) = 1;
            (*(char *)&g_gtmain_replay_list_normal_select) = 0;
        }
    } else {
        if ((input[1] & 0xc00) == 0xc00) {
            (*(char *)&g_gtmain_replay_list_delete_active) = 1;
            (*(char *)&g_gtmain_replay_list_delete_pulse) = 1;
            (*(char *)&g_gtmain_replay_list_dim_slots) = 1;
            (*(char *)&g_gtmain_replay_list_normal_select) = 0;
        } else {
            (*(char *)&g_gtmain_replay_list_delete_active) = 0;
            (*(char *)&g_gtmain_replay_list_delete_pulse) = 0;
            (*(char *)&g_gtmain_replay_list_dim_slots) = 0;
            (*(char *)&g_gtmain_replay_list_normal_select) = 1;
        }
        index = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
        switch (index) {
        case -2:
            result = -2;
            break;
        case -1:
            if ((*(char *)&g_gtmain_replay_list_delete_active))
                result = -3;
            break;
        default:
            type = ((unsigned char (*)[8])g_gtmain_replay_list_items_ptr)[index][1];
            if ((*(char *)&g_gtmain_replay_list_delete_active)) {
                if (type < 2) {
                    (*(unsigned char *)g_gtmain_replay_list_delete_timer) = 16;
                    sound = 1;
                } else if (type == 4) {
                    result = 0x40;
                    break;
                } else {
                    sound = 6;
                }
                result = -3;
                menu_play_sfx_gtmain(sound);
            } else {
                if (type == 0) {
                    result = g_gtmain_mc_replay_list_cursor[0];
                    (*(short *)&g_gtmain_replay_list_selected_idx) = result;
                } else if (type == 2) {
                    result = g_gtmain_mc_replay_list_cursor[0];
                    (*(short *)&g_gtmain_replay_list_selected_idx) = -1;
                } else if (type == 4) {
                    result = 0x40;
                } else {
                    menu_play_sfx_gtmain(6);
                }
                printf("select %d\n", result);
            }
            break;
        }
    }
    return result;
}


static void mc_replay_clear_modified(void)
{
    *(char *)&g_gtmain_replay_title_edited_flag = 0;
}
asm("\t.globl\treplay_list_clear_dirty\nreplay_list_clear_dirty = mc_replay_clear_modified\n");


int mc_replay_delete_input(int input, int replay_file)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    unsigned char v10;

    v1 = (int)g_gtmain_replay_list_delete_timer;
    v2 = *(unsigned char *)v1;
    v3 = 1;
    *(char *)&g_gtmain_replay_list_delete_active = v3;
    *(char *)&g_gtmain_replay_list_delete_pulse = v3;
    *(char *)&g_gtmain_replay_list_dim_slots = v3;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    v4 = -3;
    if (v2 != 0) {
        v5 = v2 - 0x1;
        *(char *)v1 = v5;
        if ((v5 & 0xff) == 0) {
            v6 = (int)g_gtmain_mc_replay_list_cursor;
            v7 = *(char *)v6;
            printf((int)"delete<%d>\n", v7);
            v8 = *(char *)v6;
            mc_replay_entry_delete(replay_file, v8);
            mc_build_replay_list(replay_file, 0, 1, 0, 0, 0);
        } else {
            v4 = v4;
        }
    } else {
        v9 = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
        if (v9 == -2) {
            v4 = -2;
        } else if (v9 != -1) {
            v10 = *(unsigned char *)((v9 << 3) + g_gtmain_replay_list_items_ptr + 1);
            if ((unsigned char)((unsigned int)v10 < 2) != 0) {
                *(char *)v1 = 0x10;
                *(char *)&g_gtmain_replay_title_edited_flag = v3;
                menu_play_sfx_gtmain(1);
            } else if (v10 == 5) {
                v4 = 0x41;
            } else {
                v4 = 0x40;
            }
            printf((int)"select %d\n", v4);
        }
    }
    return v4;
}


typedef struct {
    unsigned char lead_reserved;
    unsigned char entry_kind;
    unsigned char tail_reserved[6];
} ReplayListItemEntry;

int mc_replay_rename_input(int input)
{
    int ret = -1;
    int sel;
    unsigned char kind;

    *(char *)&g_gtmain_replay_list_delete_active = 1;
    *(char *)&g_gtmain_replay_list_delete_pulse = 1;
    *(char *)&g_gtmain_replay_list_dim_slots = 1;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    sel = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
    if (sel == -2) {
        ret = -2;
    } else if (sel != -1) {
        kind = ((ReplayListItemEntry *)g_gtmain_replay_list_items_ptr)[sel].entry_kind;
        if (kind < 2) {
            *(short *)&g_gtmain_replay_list_selected_idx = sel;
            ret = sel;
        } else if (kind == 5) {
            ret = 0x41;
        } else {
            ret = 0x40;
        }
        printf("select %d\n", ret);
    }
    return ret;
}


int mc_replay_select_input(int input)
{
    int ret = -1;
    int sel;

    *(char *)&g_gtmain_replay_list_delete_active = 0;
    *(char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(char *)&g_gtmain_replay_list_dim_slots = 1;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    sel = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
    if (sel == -2) {
        ret = -2;
    } else if (sel != -1) {
        if (((ReplayListItemEntry *)g_gtmain_replay_list_items_ptr)[sel].entry_kind < 2) {
            ret = sel;
        } else {
            ret = 0x40;
        }
        printf("select %d\n", ret);
    }
    return ret;
}


int mc_replay_load_input(int input)
{
    int v1;
    int v2;
    unsigned char v3;

    *(char *)&g_gtmain_replay_list_delete_active = 0;
    *(char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(char *)&g_gtmain_replay_list_dim_slots = 0;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    v1 = -1;
    v2 = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
    if (v2 == -2) {
        v1 = -2;
    } else if (v2 != v1) {
        v3 = *(unsigned char *)((v2 << 3) + g_gtmain_replay_list_items_ptr + 1);
        if (v3 == 0) {
            v1 = v2;
        } else if (v3 == 4) {
            v1 = 0x40;
        } else {
            menu_play_sfx_gtmain(6);
        }
        printf((int)"select %d\n", v1);
    }
    return v1;
}

#ifdef VERSION_US
asm("\t.globl\treplay_save_list_input\nreplay_save_list_input = mc_replay_save_input\n"
    "\t.globl\treplay_delete_list_input\nreplay_delete_list_input = mc_replay_delete_input\n"
    "\t.globl\treplay_rename_list_input_us\nreplay_rename_list_input_us = mc_replay_rename_input\n"
    "\t.globl\treplay_load_list_input_us\nreplay_load_list_input_us = mc_replay_select_input\n"
    "\t.globl\treplay_ghost_list_input\nreplay_ghost_list_input = mc_replay_load_input\n");
#elif defined(VERSION_EU)
asm("\t.globl\treplay_save_list_input_eu\nreplay_save_list_input_eu = mc_replay_save_input\n"
    "\t.globl\treplay_delete_list_input\nreplay_delete_list_input = mc_replay_delete_input\n"
    "\t.globl\treplay_rename_list_input_eu\nreplay_rename_list_input_eu = mc_replay_rename_input\n"
    "\t.globl\treplay_load_list_input_eu\nreplay_load_list_input_eu = mc_replay_select_input\n"
    "\t.globl\treplay_ghost_list_input\nreplay_ghost_list_input = mc_replay_load_input\n");
#else
asm("\t.globl\treplay_save_list_input\nreplay_save_list_input = mc_replay_save_input\n"
    "\t.globl\treplay_delete_list_input\nreplay_delete_list_input = mc_replay_delete_input\n"
    "\t.globl\treplay_rename_list_input\nreplay_rename_list_input = mc_replay_rename_input\n"
    "\t.globl\treplay_load_list_input\nreplay_load_list_input = mc_replay_select_input\n"
    "\t.globl\treplay_ghost_list_input\nreplay_ghost_list_input = mc_replay_load_input\n");
#endif
