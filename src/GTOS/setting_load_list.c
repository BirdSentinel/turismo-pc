/* The memory-card car setting lists: the load list, which checks each stored
   setting against the current car, and the save list with its delete mode. */
#include <stdio.h>
#include "setting.h"
#include "scroll_menu.h"
#include "menu_input.h"

struct ScrollMenu g_gtos_setting_list_menu_state = { 0, 0, 0, 4, 0, 0, 26, 4, 1, 0, 0, 0 };
extern struct SettingEntry *g_gtos_setting_records_ptr;
extern struct ScrollMenuItem *g_gtos_setting_menu_entries;
extern signed char *g_gtos_setting_entry_flags;
extern char g_gtos_setting_delete_mode;
extern signed char g_gtos_setting_delete_anim;
void menu_play_sfx(int);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);
void scroll_menu_set_selected();
int scroll_menu_poll();
int check_car_parts(unsigned short *target);

void setting_load_list_init(int buf)
{
    struct SettingEntry *settings;
    struct ScrollMenuItem *items;
    int count;
    int slot;

    g_gtos_setting_delete_mode = 0;
    g_gtos_setting_delete_anim = 0;
    g_gtos_setting_entry_flags = (signed char *)(buf + 17376);
    settings = ((struct SettingData *)buf)->entries;
    g_gtos_setting_records_ptr = settings;
    items = (struct ScrollMenuItem *)(buf + 16384);
    g_gtos_setting_menu_entries = items;

    printf("\nFILE ALL SIZE = 0x%x\n", sizeof(struct SettingData));
    printf("SETTING DATA TOP : 0x%x\n", settings);
    printf("LIST DATA TOP    : 0x%x (LIST1=%d, all=%d)\n", items, 8, SETTING_SLOTS);
    printf("FLAG DATA TOP    : 0x%x\n\n", g_gtos_setting_entry_flags);

    count = 0;
    for (slot = 0; slot < SETTING_SLOTS; slot++) {
        if (settings[slot].used != 0) {
            int status;
            printf("LIST %d : car<%-3.3d> setting <%s> --------------\n", slot, *(unsigned short *)settings[slot].data, settings[slot].name);
            items[count].flags = 8;
            g_gtos_setting_menu_entries[count].data = (void *)slot;
            switch (check_car_parts((unsigned short *)settings[slot].data)) {
            case SETTING_ROW_ENABLE:
                printf("\t<  oooo ENABLE DATA>\n");
                status = SETTING_ROW_ENABLE;
                break;
            case SETTING_ROW_OTHER_CAR:
                printf("\t<  ---- other car data >\n");
                status = SETTING_ROW_OTHER_CAR;
                break;
            default:
                printf("\t<  ---- need other parts. >\n");
                status = SETTING_ROW_NEED_PARTS;
                break;
            }
            g_gtos_setting_entry_flags[count] = status;
            count++;
        }
    }

    items[count].flags = 8;
    g_gtos_setting_menu_entries[count].data = (void *)-2;
    g_gtos_setting_entry_flags[count] = SETTING_ROW_EXIT;
    count++;

    g_gtos_setting_list_menu_state.count = count;
    if (count >= 5) {
        g_gtos_setting_list_menu_state.rows = 4;
    } else {
        g_gtos_setting_list_menu_state.rows = count;
    }
    g_gtos_setting_list_menu_state.items = items;
    scroll_menu_reset_gtos(&g_gtos_setting_list_menu_state);
}

int setting_load_list_input(struct MenuInput *input)
{
    int row = SCROLL_MENU_NONE;
    signed char *selected = &g_gtos_setting_list_menu_state.selected;
    unsigned int buttons = input->pressed | input->repeated;
    int current = *selected;
    int result = SCROLL_MENU_NONE;
    int status;

    if (buttons & 0x100) {
        menu_play_sfx(0);
        scroll_menu_set_selected(selected - 1, current - 10);
    } else if (buttons & 0x200) {
        menu_play_sfx(0);
        scroll_menu_set_selected(selected - 1, current + 10);
    } else {
        row = scroll_menu_poll(selected - 1, input);
    }
    if (row == SCROLL_MENU_CANCEL) {
        result = SCROLL_MENU_CANCEL;
    } else {
        if (row == SCROLL_MENU_NONE)
            return result;
        status = g_gtos_setting_entry_flags[row];
        if (status == SETTING_ROW_ENABLE) {
            result = (int)g_gtos_setting_menu_entries[row].data;
        } else if (status == SETTING_ROW_EXIT) {
            result = 120;
        } else {
            menu_play_sfx(6);
        }
        printf("select %d\n", result);
    }
    return result;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
struct MenuLayout {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
};

void scroll_menu_draw();
void setting_list_draw_status();
void setting_list_draw_row();
void font_set_code();

void setting_load_list_draw(int ot, int x, int y, int state, int bright)
{
    struct MenuLayout layout;
    int row;
    signed char *idx;

    scroll_menu_draw(ot, &g_gtos_setting_list_menu_state, x + 160, y + 59, state, bright, 1, &layout);
    font_set_code(2);
    row = 0;
    idx = layout.idx;
    for (;;) {
        int selected;
        if (*idx < 0)
            break;
        if (*idx == g_gtos_setting_list_menu_state.selected) {
            selected = 1;
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_entry_flags[*idx]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[row], layout.y[row], layout.alpha[row],
                      (int)g_gtos_setting_menu_entries[*idx].data, g_gtos_setting_entry_flags[*idx], selected, 0);
        row++;
        idx++;
    }
}

extern unsigned short g_gtos_setting_new_slot_idx;
extern char g_gtos_setting_ui_flags[3];
int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu);

void setting_save_list_build(char *buffer)
{
    int free_slot = -1;
    struct SettingEntry *settings;
    struct ScrollMenuItem *items;
    int count, slot, cursor;

    g_gtos_setting_ui_flags[1] = 0;
    g_gtos_setting_ui_flags[2] = 0;
    g_gtos_setting_entry_flags = (signed char *)(buffer + 0x43e0);
    settings = ((struct SettingData *)buffer)->entries;
    g_gtos_setting_records_ptr = settings;
    items = (struct ScrollMenuItem *)(buffer + 0x4000);
    g_gtos_setting_menu_entries = items;
    printf("\nFILE ALL SIZE = %x\n", sizeof(struct SettingData));
    printf("SETTING DATA TOP : %x\n", settings);
    printf("LIST DATA TOP    : %x\n", items);
    printf("FLAG DATA TOP    : %x\n\n", g_gtos_setting_entry_flags);
    count = 0;
    for (slot = 0; slot < SETTING_SLOTS; ++slot) {
        if (settings[slot].used) {
            printf("%d : car<%-3.3d> setting <%s>.\n", slot, *(unsigned short *)settings[slot].data, settings[slot].name);
            items[count].flags = 8;
            g_gtos_setting_menu_entries[count].data = (void *)slot;
            g_gtos_setting_entry_flags[count++] = SETTING_ROW_OVERWRITE;
        } else if (free_slot < 0) {
            free_slot = slot;
        }
    }
    g_gtos_setting_ui_flags[0] = 0;
    cursor = count;
    if (free_slot >= 0) {
        g_gtos_setting_new_slot_idx = cursor;
        printf("%d : new setting\n", free_slot);
        items[cursor].flags = 8;
        g_gtos_setting_menu_entries[cursor].data = (void *)free_slot;
        g_gtos_setting_entry_flags[cursor] = SETTING_ROW_NEW;
        ++count;
        g_gtos_setting_ui_flags[0] = 1;
    } else {
        g_gtos_setting_new_slot_idx = 0xffff;
    }
    items[count].flags = 8;
    g_gtos_setting_menu_entries[count].data = (void *)-2;
    g_gtos_setting_entry_flags[count++] = SETTING_ROW_EXIT;
    g_gtos_setting_list_menu_state.count = count;
    if (count >= 5) {
        g_gtos_setting_list_menu_state.rows = 4;
    } else {
        g_gtos_setting_list_menu_state.rows = count;
    }
    g_gtos_setting_list_menu_state.items = items;
    scroll_menu_reset_gtos(&g_gtos_setting_list_menu_state);
    g_gtos_setting_list_menu_state.selected = cursor;
    scroll_menu_sync_previous_gtos(&g_gtos_setting_list_menu_state);
}

void setting_delete_slot(struct SettingData *, int);

int setting_save_list_input(char *buffer, unsigned short *pad)
{
    int row = SCROLL_MENU_NONE;
    int result = SCROLL_MENU_NONE;
    int buttons, cursor, status;

    if (g_gtos_setting_ui_flags[2] > 0) {
        --g_gtos_setting_ui_flags[2];
        result = -3;
        if (g_gtos_setting_ui_flags[2] == 0) {
            printf("delete<%d>\n", g_gtos_setting_list_menu_state.selected);
            setting_delete_slot((struct SettingData *)buffer, g_gtos_setting_list_menu_state.selected);
            setting_save_list_build(buffer);
            g_gtos_setting_ui_flags[1] = 1;
        }
    } else {
        char *mode = &g_gtos_setting_delete_mode;
        *mode = 0;
        g_gtos_setting_ui_flags[2] = 0;
        if ((pad[1] & 0xc00) == 0xc00) {
            *mode = 1;
        }
        buttons = pad[2] | pad[4];
        cursor = g_gtos_setting_list_menu_state.selected;
        if (buttons & 0x100) {
            menu_play_sfx(0);
            scroll_menu_set_selected(&g_gtos_setting_list_menu_state, cursor - 10);
        } else if (buttons & 0x200) {
            menu_play_sfx(0);
            scroll_menu_set_selected(&g_gtos_setting_list_menu_state, cursor + 10);
        } else {
            row = scroll_menu_poll(&g_gtos_setting_list_menu_state, pad);
        }
        if (g_gtos_setting_ui_flags[1]) {
            if (row == SCROLL_MENU_CANCEL) {
                result = SCROLL_MENU_CANCEL;
            } else if (row == SCROLL_MENU_NONE) {
                result = -3;
            } else {
                status = g_gtos_setting_entry_flags[row];
                result = -3;
                if (status == SETTING_ROW_EXIT) {
                    result = 120;
                } else if (status == SETTING_ROW_NEW) {
                    menu_play_sfx(6);
                } else {
                    g_gtos_setting_ui_flags[2] = 16;
                    menu_play_sfx(1);
                }
            }
        } else {
            if (row == SCROLL_MENU_CANCEL) {
                result = SCROLL_MENU_CANCEL;
            } else if (row != SCROLL_MENU_NONE) {
                if (g_gtos_setting_entry_flags[row] == SETTING_ROW_EXIT) {
                    result = 120;
                } else {
                    result = (int)g_gtos_setting_menu_entries[row].data;
                }
                printf("select %d\n", result);
            }
        }
    }
    return result;
}
#endif
