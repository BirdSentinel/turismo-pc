#ifdef VERSION_US
#include <sys/types.h>
#include <stdio.h>
#include "scroll_menu.h"

struct Setting {
    char name[18];
    unsigned short car;
    char tuning_payload[94];
    short occupied;
};

struct Selection {
    unsigned char flags;
    int value;
};

struct MenuState {
    signed char count;
    signed char cursor;
    signed char visibleCount;
    signed char extraY;
    struct Selection *entries;
    unsigned char flags;
    signed char itemHeight;
    signed char fieldA;
    signed char fieldB;
    signed char previousCursor;
    signed char scrollDirection;
    signed char scrollTicks;
};

struct MenuLayout {
    short scroll;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
};

struct MenuInput {
    unsigned short edge_mask_and_held[2];
    unsigned short pressed;
    unsigned short released;
    unsigned short repeated;
};

struct SettingData;

struct MenuState g_gtos_setting_list_menu_us = { 0, 0, 0, 4, 0, 0, 26, 4, 1, 0, 0, 0 };
extern unsigned short g_gtos_setting_new_slot_idx_us;
extern struct Setting *g_gtos_setting_data_ptr_us;
extern struct Selection *g_gtos_setting_list_entries_us;
extern signed char *g_gtos_setting_compat_flags_us;
extern char g_gtos_setting_list_ops_us[3];
extern char g_gtos_setting_delete_mode_us;
extern signed char g_gtos_setting_pending_flag_us;
int pack_gray_rgb(int);
void menu_play_sfx(int);
void scroll_menu_reset_gtos();
void scroll_menu_set_selected();
int scroll_menu_sync_previous_gtos();
int scroll_menu_poll();
void scroll_menu_draw(int, void *, int, int, int, int, int, int);
void setting_delete_slot_us(struct SettingData *, int);
void setting_list_draw_status(int, int, int, int);
void setting_list_draw_row(int, int, int, int, int, int, int, int);
int check_car_parts();
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(int);
void setting_save_list_build_us(char *);

void setting_load_list_build_us(int buf)
{
    struct Setting *cars;
    struct Selection *entries;
    int count;
    int i;

    g_gtos_setting_delete_mode_us = 0;
    g_gtos_setting_pending_flag_us = 0;
    g_gtos_setting_compat_flags_us = (signed char *)(buf + 17376);
    cars = (struct Setting *)(buf + 512);
    g_gtos_setting_data_ptr_us = cars;
    entries = (struct Selection *)(buf + 16384);
    g_gtos_setting_list_entries_us = entries;

    printf("\nFILE ALL SIZE = 0x%x\n", 14436);
    printf("SETTING DATA TOP : 0x%x\n", cars);
    printf("LIST DATA TOP    : 0x%x (LIST1=%d, all=%d)\n", entries, 8, 120);
    printf("FLAG DATA TOP    : 0x%x\n\n", g_gtos_setting_compat_flags_us);

    count = 0;
    for (i = 0; i < 120; i++) {
        if (cars[i].occupied != 0) {
            int status;
            printf("LIST %d : car<%-3.3d> setting <%s> --------------\n", i, cars[i].car, &cars[i]);
            entries[count].flags = 8;
            g_gtos_setting_list_entries_us[count].value = i;
            switch (check_car_parts(&cars[i].car)) {
            case 0:
                printf("\t<  oooo ENABLE DATA>\n");
                status = 0;
                break;
            case -1:
                printf("\t<  ---- other car data >\n");
                status = -1;
                break;
            default:
                printf("\t<  ---- need other parts. >\n");
                status = -2;
                break;
            }
            g_gtos_setting_compat_flags_us[count] = status;
            count++;
        }
    }

    entries[count].flags = 8;
    g_gtos_setting_list_entries_us[count].value = -2;
    g_gtos_setting_compat_flags_us[count] = 2;
    count++;

    g_gtos_setting_list_menu_us.count = count;
    if (count >= 5) {
        g_gtos_setting_list_menu_us.visibleCount = 4;
    } else {
        g_gtos_setting_list_menu_us.visibleCount = count;
    }
    g_gtos_setting_list_menu_us.entries = entries;
    scroll_menu_reset_gtos(&g_gtos_setting_list_menu_us);
}

int setting_load_list_input_us(struct MenuInput *input)
{
    int selected = -1;
    signed char *cursor = (signed char *)&g_gtos_setting_list_menu_us + 1;
    unsigned int buttons = input->pressed | input->repeated;
    int current = *cursor;
    int result = -1;
    int kind;

    if (buttons & 0x100) {
        menu_play_sfx(0);
        scroll_menu_set_selected(cursor - 1, current - 10);
    } else if (buttons & 0x200) {
        menu_play_sfx(0);
        scroll_menu_set_selected(cursor - 1, current + 10);
    } else {
        selected = scroll_menu_poll(cursor - 1, input);
    }
    if (selected == -2) {
        result = -2;
    } else {
        if (selected == -1)
            return result;
        kind = g_gtos_setting_compat_flags_us[selected];
        if (kind == 0) {
            result = g_gtos_setting_list_entries_us[selected].value;
        } else if (kind == 2) {
            result = 120;
        } else {
            menu_play_sfx(6);
        }
        printf("select %d\n", result);
    }
    return result;
}

void mc_setting_list_draw_us(int ot, int x, int y, int state, int brightness)
{
    struct MenuLayout layout;
    int i;
    int index;
    signed char *item;

    scroll_menu_draw(ot, &g_gtos_setting_list_menu_us, x + 160, y + 59, state, brightness, 1, (int)&layout);
    font_set_code(2);
    i = 0;
    item = layout.idx;
    for (;;) {
        int selected;
        index = *item;
        if (index < 0)
            break;
        if (index == g_gtos_setting_list_menu_us.cursor) {
            selected = 1;
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(brightness >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_compat_flags_us[*item]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[i], layout.y[i], layout.alpha[i],
                      g_gtos_setting_list_entries_us[*item].value, g_gtos_setting_compat_flags_us[*item], selected, 0);
        i++;
        item++;
    }
}

void setting_save_list_build_us(char *buffer)
{
    int freeSlot = -1;
    struct Setting *setting;
    struct Selection *list;
    int count, slot, cursor;

    g_gtos_setting_list_ops_us[1] = 0;
    g_gtos_setting_list_ops_us[2] = 0;
    g_gtos_setting_compat_flags_us = (signed char *)(buffer + 0x43e0);
    setting = (struct Setting *)(buffer + 0x200);
    g_gtos_setting_data_ptr_us = setting;
    list = (struct Selection *)(buffer + 0x4000);
    g_gtos_setting_list_entries_us = list;
    printf("\nFILE ALL SIZE = %x\n", 0x3864);
    printf("SETTING DATA TOP : %x\n", setting);
    printf("LIST DATA TOP    : %x\n", list);
    printf("FLAG DATA TOP    : %x\n\n", g_gtos_setting_compat_flags_us);
    count = 0;
    for (slot = 0; slot < 120; ++slot) {
        if (setting[slot].occupied) {
            printf("%d : car<%-3.3d> setting <%s>.\n", slot, setting[slot].car, setting[slot].name);
            list[count].flags = 8;
            g_gtos_setting_list_entries_us[count].value = slot;
            g_gtos_setting_compat_flags_us[count++] = 1;
        } else if (freeSlot < 0) {
            freeSlot = slot;
        }
    }
    g_gtos_setting_list_ops_us[0] = 0;
    cursor = count;
    if (freeSlot >= 0) {
        g_gtos_setting_new_slot_idx_us = cursor;
        printf("%d : new setting\n", freeSlot);
        list[cursor].flags = 8;
        g_gtos_setting_list_entries_us[cursor].value = freeSlot;
        g_gtos_setting_compat_flags_us[cursor] = 3;
        ++count;
        g_gtos_setting_list_ops_us[0] = 1;
    } else {
        g_gtos_setting_new_slot_idx_us = 0xffff;
    }
    list[count].flags = 8;
    g_gtos_setting_list_entries_us[count].value = -2;
    g_gtos_setting_compat_flags_us[count++] = 2;
    g_gtos_setting_list_menu_us.count = count;
    if (count >= 5) {
        g_gtos_setting_list_menu_us.visibleCount = 4;
    } else {
        g_gtos_setting_list_menu_us.visibleCount = count;
    }
    g_gtos_setting_list_menu_us.entries = list;
    scroll_menu_reset_gtos((int)&g_gtos_setting_list_menu_us);
    g_gtos_setting_list_menu_us.cursor = cursor;
    scroll_menu_sync_previous_gtos((int)&g_gtos_setting_list_menu_us);
}

int setting_save_list_input_us(char *buffer, unsigned short *pad)
{
    int item = -1;
    int result = -1;
    int buttons, cursor, flag;

    if (g_gtos_setting_list_ops_us[2] > 0) {
        --g_gtos_setting_list_ops_us[2];
        result = -3;
        if (g_gtos_setting_list_ops_us[2] == 0) {
            printf("delete<%d>\n", g_gtos_setting_list_menu_us.cursor);
            setting_delete_slot_us((struct SettingData *)buffer, g_gtos_setting_list_menu_us.cursor);
            setting_save_list_build_us(buffer);
            g_gtos_setting_list_ops_us[1] = 1;
        }
    } else {
        char *mode = &g_gtos_setting_delete_mode_us;
        *mode = 0;
        g_gtos_setting_list_ops_us[2] = 0;
        if ((pad[1] & 0xc00) == 0xc00) {
            *mode = 1;
        }
        buttons = pad[2] | pad[4];
        cursor = g_gtos_setting_list_menu_us.cursor;
        if (buttons & 0x100) {
            menu_play_sfx(0);
            scroll_menu_set_selected((int)&g_gtos_setting_list_menu_us, cursor - 10);
        } else if (buttons & 0x200) {
            menu_play_sfx(0);
            scroll_menu_set_selected((int)&g_gtos_setting_list_menu_us, cursor + 10);
        } else {
            item = scroll_menu_poll((struct ScrollMenu *)&g_gtos_setting_list_menu_us, pad);
        }
        if (g_gtos_setting_list_ops_us[1]) {
            if (item == -2) {
                result = -2;
            } else if (item == -1) {
                result = -3;
            } else {
                flag = g_gtos_setting_compat_flags_us[item];
                result = -3;
                if (flag == 2) {
                    result = 120;
                } else if (flag == 3) {
                    menu_play_sfx(6);
                } else {
                    g_gtos_setting_list_ops_us[2] = 16;
                    menu_play_sfx(1);
                }
            }
        } else {
            if (item == -2) {
                result = -2;
            } else if (item != -1) {
                if (g_gtos_setting_compat_flags_us[item] == 2) {
                    result = 120;
                } else {
                    result = g_gtos_setting_list_entries_us[item].value;
                }
                printf("select %d\n", result);
            }
        }
    }
    return result;
}
asm("\t.globl\tsetting_save_list_input\nsetting_save_list_input = setting_save_list_input_us\n");
#endif
