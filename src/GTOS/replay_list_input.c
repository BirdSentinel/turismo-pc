#include <sys/types.h>
#include <stdio.h>

typedef struct {
    unsigned char item_flags;
    unsigned char kind;
    unsigned char pad[6];
} ReplayListEntry;

extern char g_gtos_replay_list_menu_state[];
extern char g_gtos_replay_list_menu_cursor[];
struct ListItem;
extern struct ListItem *g_gtos_replay_list_items;
extern signed char g_gtos_replay_list_dirty;
extern signed char g_gtos_replay_delete_chord;
extern int g_gtos_replay_delete_tint;
extern int g_gtos_replay_normal_mode;
extern int g_gtos_replay_delete_filter;
extern char g_gtos_replay_delete_anim[];
extern int g_gtos_replay_edit_slot;

#ifdef VERSION_EU
extern char g_gtos_replay_list_menu_eu[];
extern char g_gtos_replay_list_cursor_eu[];
extern int g_gtos_replay_list_entries_eu;
extern int g_gtos_replay_delete_mode_eu;
extern int g_gtos_replay_delete_tint_eu;
extern int g_gtos_replay_delete_confirm_eu;
extern int g_gtos_replay_dim_ineligible_eu;
extern char g_gtos_replay_delete_anim_eu[];
extern int g_gtos_replay_selected_slot_eu;
int replay_list_build_eu();
#elif defined(VERSION_US)
extern char g_gtos_replay_list_menu_us[];
extern int g_gtos_opt_flags_or_replay_entries;
extern int g_gtos_replay_delete_mode_us;
extern int g_gtos_replay_delete_tint_us;
extern int g_gtos_replay_delete_confirm_us;
extern int g_gtos_replay_dim_ineligible_us;
extern int g_gtos_replay_selected_slot_us;
#endif

void replay_dir_delete();
void menu_play_sfx(int);
int scroll_menu_poll();
int replay_list_build();

#ifdef VERSION_EU
int replay_save_list_input_eu(unsigned short *input, int replay_buf, int replay_size)
{
    int result = -1;
    int slot;
    unsigned int type;
    int sound;

    if ((*(unsigned char *)g_gtos_replay_delete_anim_eu) != 0) {
        result = -3;
        if (--(*(unsigned char *)g_gtos_replay_delete_anim_eu) == 0) {
            printf("delete<%d>\n", g_gtos_replay_list_cursor_eu[0]);
            replay_dir_delete(replay_buf, g_gtos_replay_list_cursor_eu[0]);
            replay_list_build_eu(replay_buf, replay_size, 0, 0, 0, 0);
            (*(char *)&g_gtos_replay_delete_mode_eu) = 1;
            (*(char *)&g_gtos_replay_delete_tint_eu) = 1;
            (*(char *)&g_gtos_replay_dim_ineligible_eu) = 1;
            (*(char *)&g_gtos_replay_delete_confirm_eu) = 0;
        }
    } else {
        if ((input[1] & 0xc00) == 0xc00) {
            (*(char *)&g_gtos_replay_delete_mode_eu) = 1;
            (*(char *)&g_gtos_replay_delete_tint_eu) = 1;
            (*(char *)&g_gtos_replay_dim_ineligible_eu) = 1;
            (*(char *)&g_gtos_replay_delete_confirm_eu) = 0;
        } else {
            (*(char *)&g_gtos_replay_delete_mode_eu) = 0;
            (*(char *)&g_gtos_replay_delete_tint_eu) = 0;
            (*(char *)&g_gtos_replay_dim_ineligible_eu) = 0;
            (*(char *)&g_gtos_replay_delete_confirm_eu) = 1;
        }
        slot = scroll_menu_poll(g_gtos_replay_list_menu_eu, input);
        switch (slot) {
        case -2:
            result = -2;
            break;
        case -1:
            if ((*(char *)&g_gtos_replay_delete_mode_eu))
                result = -3;
            break;
        default:
            type = ((unsigned char (*)[8])g_gtos_replay_list_entries_eu)[slot][1];
            if ((*(char *)&g_gtos_replay_delete_mode_eu)) {
                if (type < 2) {
                    (*(unsigned char *)g_gtos_replay_delete_anim_eu) = 16;
                    sound = 1;
                } else if (type == 4) {
                    result = 64;
                    break;
                } else {
                    sound = 6;
                }
                result = -3;
                menu_play_sfx(sound);
            } else {
                if (type == 0) {
                    result = g_gtos_replay_list_cursor_eu[0];
                    (*(short *)&g_gtos_replay_selected_slot_eu) = result;
                } else if (type == 2) {
                    result = g_gtos_replay_list_cursor_eu[0];
                    (*(short *)&g_gtos_replay_selected_slot_eu) = -1;
                } else if (type == 4) {
                    result = 64;
                } else {
                    menu_play_sfx(6);
                }
                printf("select %d\n", result);
            }
            break;
        }
    }
    return result;
}
#else
int replay_save_list_input(unsigned short *input, int replay_buf, int replay_size)
{
    int result = -1;
    int selected;
    unsigned int kind;
    int sound;

    if ((*(unsigned char *)g_gtos_replay_delete_anim) != 0) {
        result = -3;
        if (--(*(unsigned char *)g_gtos_replay_delete_anim) == 0) {
            printf("delete<%d>\n", g_gtos_replay_list_menu_cursor[0]);
            replay_dir_delete(replay_buf, g_gtos_replay_list_menu_cursor[0]);
            replay_list_build(replay_buf, replay_size, 0, 0, 0, 0);
            g_gtos_replay_delete_chord = 1;
            *(char *)&g_gtos_replay_delete_tint = 1;
            *(char *)&g_gtos_replay_delete_filter = 1;
            *(char *)&g_gtos_replay_normal_mode = 0;
        }
    } else {
        if ((input[1] & 0xc00) == 0xc00) {
            g_gtos_replay_delete_chord = 1;
            *(char *)&g_gtos_replay_delete_tint = 1;
            *(char *)&g_gtos_replay_delete_filter = 1;
            *(char *)&g_gtos_replay_normal_mode = 0;
        } else {
            g_gtos_replay_delete_chord = 0;
            *(char *)&g_gtos_replay_delete_tint = 0;
            *(char *)&g_gtos_replay_delete_filter = 0;
            *(char *)&g_gtos_replay_normal_mode = 1;
        }
        selected = scroll_menu_poll(g_gtos_replay_list_menu_state, input);
        switch (selected) {
        case -2:
            result = -2;
            break;
        case -1:
            if (g_gtos_replay_delete_chord)
                result = -3;
            break;
        default:
            kind = ((ReplayListEntry *)g_gtos_replay_list_items)[selected].kind;
            if (g_gtos_replay_delete_chord) {
                if (kind < 2) {
                    (*(unsigned char *)g_gtos_replay_delete_anim) = 0x10;
                    sound = 1;
                } else if (kind == 4) {
                    result = 0x40;
                    break;
                } else {
                    sound = 6;
                }
                menu_play_sfx(sound);
                result = -3;
            } else {
                if (kind == 0) {
                    result = g_gtos_replay_list_menu_cursor[0];
                    *(short *)&g_gtos_replay_edit_slot = result;
                } else if (kind == 2) {
                    result = g_gtos_replay_list_menu_cursor[0];
                    *(short *)&g_gtos_replay_edit_slot = -1;
                } else if (kind == 4) {
                    result = 0x40;
                } else {
                    menu_play_sfx(6);
                }
                printf("select %d\n", result);
            }
            break;
        }
    }
    return result;
}
#endif

void replay_list_clear_dirty(void)
{
    g_gtos_replay_list_dirty = 0;
}

int replay_delete_list_input(int input, int replay_buf)
{
    unsigned char *timer;
    int count;
    int one;
    int result;
    int selected;
    unsigned char kind;
    ReplayListEntry *entries;

    timer = (unsigned char *)g_gtos_replay_delete_anim;
    count = *timer;
    one = 1;
    g_gtos_replay_delete_chord = one;
    *(char *)&g_gtos_replay_delete_tint = one;
    *(char *)&g_gtos_replay_delete_filter = one;
    *(char *)&g_gtos_replay_normal_mode = 0;
    result = -3;
    if (count != 0) {
        count--;
        *timer = count;
        if ((count & 0xff) == 0) {
            printf("delete<%d>\n", g_gtos_replay_list_menu_cursor[0]);
            replay_dir_delete(replay_buf, g_gtos_replay_list_menu_cursor[0]);
            replay_list_build(replay_buf, 0, 1, 0, 0, 0);
        }
    } else {
        selected = scroll_menu_poll(g_gtos_replay_list_menu_state, input);
        if (selected == -2) {
            result = -2;
        } else if (selected != -1) {
            entries = (ReplayListEntry *)g_gtos_replay_list_items;
            kind = entries[selected].kind;
            if (kind < 2) {
                *timer = 0x10;
                g_gtos_replay_list_dirty = one;
                menu_play_sfx(1);
            } else if (kind == 5) {
                result = 0x41;
            } else {
                result = 0x40;
            }
            printf("select %d\n", result);
        }
    }
    return result;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
int replay_rename_list_input(int input)
{
    int result;
    int selected;
    unsigned char kind;
    ReplayListEntry *entries;

    g_gtos_replay_delete_chord = 1;
    *(char *)&g_gtos_replay_delete_tint = 1;
    *(char *)&g_gtos_replay_delete_filter = 1;
    *(char *)&g_gtos_replay_normal_mode = 0;
    result = -1;
    selected = scroll_menu_poll(g_gtos_replay_list_menu_state, input);
    if (selected == -2) {
        result = -2;
    } else if (selected != result) {
        entries = (ReplayListEntry *)g_gtos_replay_list_items;
        kind = entries[selected].kind;
        if (kind < 2) {
            *(short *)&g_gtos_replay_edit_slot = selected;
            result = selected;
        } else if (kind == 5) {
            result = 0x41;
        } else {
            result = 0x40;
        }
        printf("select %d\n", result);
    }
    return result;
}

int replay_load_list_input(void *input)
{
    int selected;
    int result;
    ReplayListEntry *entries;

    g_gtos_replay_delete_chord = 0;
    *(char *)&g_gtos_replay_delete_tint = 0;
    *(char *)&g_gtos_replay_delete_filter = 1;
    *(char *)&g_gtos_replay_normal_mode = 0;
    result = -1;
    selected = scroll_menu_poll(g_gtos_replay_list_menu_state, input);
    if (selected == -2) {
        result = -2;
    } else if (selected != -1) {
        entries = (ReplayListEntry *)g_gtos_replay_list_items;
        if (entries[selected].kind < 2) {
            result = selected;
        } else {
            result = 0x40;
        }
        printf("select %d\n", result);
    }
    return result;
}
#endif

#ifdef VERSION_EU
int replay_rename_list_input_eu(int input)
{
    int selected;
    int result;
    unsigned char kind;
    ReplayListEntry *entries;

    *(char *)&g_gtos_replay_delete_mode_eu = 1;
    *(char *)&g_gtos_replay_delete_tint_eu = 1;
    *(char *)&g_gtos_replay_dim_ineligible_eu = 1;
    *(char *)&g_gtos_replay_delete_confirm_eu = 0;
    result = -1;
    selected = scroll_menu_poll(g_gtos_replay_list_menu_eu, input);
    if (selected == -2) {
        result = -2;
    } else if (selected != result) {
        entries = (ReplayListEntry *)g_gtos_replay_list_entries_eu;
        kind = entries[selected].kind;
        if (kind < 2) {
            *(short *)&g_gtos_replay_selected_slot_eu = selected;
            result = selected;
        } else if (kind == 5) {
            result = 0x41;
        } else {
            result = 0x40;
        }
        printf("select %d\n", result);
    }
    return result;
}

int replay_load_list_input_eu(int input)
{
    int v2;
    int v3;

    *(char *)&g_gtos_replay_delete_mode_eu = 0;
    *(char *)&g_gtos_replay_delete_tint_eu = 0;
    *(char *)&g_gtos_replay_dim_ineligible_eu = 1;
    *(char *)&g_gtos_replay_delete_confirm_eu = 0;
    v3 = -1;
    v2 = scroll_menu_poll((int)g_gtos_replay_list_menu_eu, input);
    if (v2 == -2) {
        v3 = -2;
    } else if (v2 != v3) {
        v3 = 0x40;
        if (*(unsigned char *)((v2 << 3) + g_gtos_replay_list_entries_eu + 1) < 2)
            v3 = v2;
        printf("select %d\n", v3);
    }
    return v3;
}
#endif

#ifdef VERSION_US
int replay_rename_list_input_us(int input)
{
    int v2;
    int v3;
    unsigned char v4;

    *(char *)&g_gtos_replay_delete_mode_us = 1;
    *(char *)&g_gtos_replay_delete_tint_us = 1;
    *(char *)&g_gtos_replay_dim_ineligible_us = 1;
    *(char *)&g_gtos_replay_delete_confirm_us = 0;
    v3 = -1;
    v2 = scroll_menu_poll((int)g_gtos_replay_list_menu_us, input);
    if (v2 == -2) {
        v3 = -2;
    } else if (v2 != v3) {
        v4 = *(unsigned char *)((v2 << 3) + g_gtos_opt_flags_or_replay_entries + 1);
        if ((unsigned char)((unsigned int)v4 < 2) != 0) {
            *(short *)&g_gtos_replay_selected_slot_us = v2;
            v3 = v2;
        } else if (v4 == 5) {
            v3 = 0x41;
        } else {
            v3 = 0x40;
        }
        printf((int)"select %d\n", v3);
    }
    return v3;
}

int replay_load_list_input_us(int input)
{
    int v2;
    int v3;

    *(char *)&g_gtos_replay_delete_mode_us = 0;
    *(char *)&g_gtos_replay_delete_tint_us = 0;
    *(char *)&g_gtos_replay_dim_ineligible_us = 1;
    *(char *)&g_gtos_replay_delete_confirm_us = 0;
    v3 = -1;
    v2 = scroll_menu_poll((int)g_gtos_replay_list_menu_us, input);
    if (v2 == -2) {
        v3 = -2;
    } else if (v2 != v3) {
        v3 = 0x40;
        if (*(unsigned char *)((v2 << 3) + g_gtos_opt_flags_or_replay_entries + 1) < 2)
            v3 = v2;
        printf("select %d\n", v3);
    }
    return v3;
}
#endif

int replay_ghost_list_input(int input)
{
    int v1;
    int v2;
    unsigned char v3;

    g_gtos_replay_delete_chord = 0;
    *(char *)&g_gtos_replay_delete_tint = 0;
    *(char *)&g_gtos_replay_delete_filter = 0;
    *(char *)&g_gtos_replay_normal_mode = 0;
    v1 = -1;
    v2 = scroll_menu_poll((int)g_gtos_replay_list_menu_state, input);
    if (v2 == -2) {
        v1 = -2;
    } else if (v2 != v1) {
        v3 = *(unsigned char *)((v2 << 3) + (int)g_gtos_replay_list_items + 1);
        if (v3 == 0) {
            v1 = v2;
        } else if (v3 == 4) {
            v1 = 0x40;
        } else {
            menu_play_sfx(6);
        }
        printf((int)"select %d\n", v1);
    }
    return v1;
}

#ifdef VERSION_US
const char g_us_cup_empty[4] = "";
#elif defined(VERSION_EU)
const char g_eu_cup_empty[4] = "";
#endif
