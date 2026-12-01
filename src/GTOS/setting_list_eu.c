#ifdef VERSION_EU
#include <stdio.h>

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

struct MenuState g_gtos_setting_list_menu_eu = { 0, 0, 0, 4, 0, 0, 26, 4, 1, 0, 0, 0 };
extern struct Setting *g_gtos_setting_data_ptr_eu;
extern struct Selection *g_gtos_setting_list_entries_eu;
extern signed char *g_gtos_setting_compat_flags_eu;
extern char g_gtos_setting_delete_mode_eu;
extern signed char g_gtos_setting_pending_flag_eu;
void menu_play_sfx(int);
void scroll_menu_reset_gtos();
void scroll_menu_set_selected();
int scroll_menu_poll();
int check_car_parts();

void setting_load_list_build_eu(int buf)
{
    struct Setting *cars;
    struct Selection *entries;
    int count;
    int i;

    g_gtos_setting_delete_mode_eu = 0;
    g_gtos_setting_pending_flag_eu = 0;
    g_gtos_setting_compat_flags_eu = (signed char *)(buf + 17376);
    cars = (struct Setting *)(buf + 512);
    g_gtos_setting_data_ptr_eu = cars;
    entries = (struct Selection *)(buf + 16384);
    g_gtos_setting_list_entries_eu = entries;

    printf("\nFILE ALL SIZE = 0x%x\n", 14436);
    printf("SETTING DATA TOP : 0x%x\n", cars);
    printf("LIST DATA TOP    : 0x%x (LIST1=%d, all=%d)\n", entries, 8, 120);
    printf("FLAG DATA TOP    : 0x%x\n\n", g_gtos_setting_compat_flags_eu);

    count = 0;
    for (i = 0; i < 120; i++) {
        if (cars[i].occupied != 0) {
            int status;
            printf("LIST %d : car<%-3.3d> setting <%s> --------------\n", i, cars[i].car, &cars[i]);
            entries[count].flags = 8;
            g_gtos_setting_list_entries_eu[count].value = i;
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
            g_gtos_setting_compat_flags_eu[count] = status;
            count++;
        }
    }

    entries[count].flags = 8;
    g_gtos_setting_list_entries_eu[count].value = -2;
    g_gtos_setting_compat_flags_eu[count] = 2;
    count++;

    g_gtos_setting_list_menu_eu.count = count;
    if (count >= 5) {
        g_gtos_setting_list_menu_eu.visibleCount = 4;
    } else {
        g_gtos_setting_list_menu_eu.visibleCount = count;
    }
    g_gtos_setting_list_menu_eu.entries = entries;
    scroll_menu_reset_gtos(&g_gtos_setting_list_menu_eu);
}

int setting_load_list_input_eu(int input)
{
    int index = -1;
    char *selection = (char *)&g_gtos_setting_list_menu_eu + 1;
    int result = -1;
    int current = *selection;
    unsigned int buttons = *(unsigned short *)(input + 4) | *(unsigned short *)(input + 8);

    if (buttons & 0x100) {
        menu_play_sfx(0);
        scroll_menu_set_selected(selection - 1, current - 10);
    } else if (buttons & 0x200) {
        menu_play_sfx(0);
        scroll_menu_set_selected(selection - 1, current + 10);
    } else {
        index = scroll_menu_poll(selection - 1, input);
    }
    if (index == -2) {
        result = -2;
    } else if (index != -1) {
        int kind = g_gtos_setting_compat_flags_eu[index];
        if (kind == 0) {
            result = g_gtos_setting_list_entries_eu[index].value;
        } else if (kind == 2) {
            result = 120;
        } else {
            menu_play_sfx(6);
        }
        printf("select %d\n", result);
    }
    return result;
}
#endif

#ifdef VERSION_EU
struct MenuLayout {
    short scroll;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
};

extern struct MenuState g_gtos_setting_list_menu_eu;
int pack_gray_rgb(int);
void scroll_menu_draw(int, void *, int, int, int, int, int, int);
void setting_list_draw_status(int, int, int, int);
void setting_list_draw_row(int, int, int, int, int, int, int, int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(int);

void mc_setting_list_draw_eu(int ot, int x, int y, int state, int brightness)
{
    struct MenuLayout layout;
    int i;
    signed char *item;

    scroll_menu_draw(ot, &g_gtos_setting_list_menu_eu, x + 160, y + 59, state, brightness, 1, (int)&layout);
    font_set_code(2);
    i = 0;
    item = layout.idx;
    for (;;) {
        int selected;
        if (*item < 0)
            break;
        if (*item == g_gtos_setting_list_menu_eu.cursor) {
            selected = 1;
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(brightness >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_compat_flags_eu[*item]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[i], layout.y[i], layout.alpha[i],
                      g_gtos_setting_list_entries_eu[*item].value, g_gtos_setting_compat_flags_eu[*item], selected, 0);
        i++;
        item++;
    }
}
#endif

#ifdef VERSION_EU

extern unsigned short g_gtos_setting_new_slot_idx_eu;
extern char g_gtos_setting_list_ops_eu[3];
void scroll_menu_reset_gtos(int);
int scroll_menu_sync_previous_gtos(int);

void setting_save_list_build_eu(char *buffer)
{
    int freeSlot = -1;
    struct Setting *setting;
    struct Selection *list;
    int count, slot, cursor;

    g_gtos_setting_list_ops_eu[1] = 0;
    g_gtos_setting_list_ops_eu[2] = 0;
    g_gtos_setting_compat_flags_eu = (signed char *)(buffer + 0x43e0);
    setting = (struct Setting *)(buffer + 0x200);
    g_gtos_setting_data_ptr_eu = setting;
    list = (struct Selection *)(buffer + 0x4000);
    g_gtos_setting_list_entries_eu = list;
    printf("\nFILE ALL SIZE = %x\n", 0x3864);
    printf("SETTING DATA TOP : %x\n", setting);
    printf("LIST DATA TOP    : %x\n", list);
    printf("FLAG DATA TOP    : %x\n\n", g_gtos_setting_compat_flags_eu);
    count = 0;
    for (slot = 0; slot < 120; ++slot) {
        if (setting[slot].occupied) {
            printf("%d : car<%-3.3d> setting <%s>.\n", slot, setting[slot].car, setting[slot].name);
            list[count].flags = 8;
            g_gtos_setting_list_entries_eu[count].value = slot;
            g_gtos_setting_compat_flags_eu[count++] = 1;
        } else if (freeSlot < 0) {
            freeSlot = slot;
        }
    }
    g_gtos_setting_list_ops_eu[0] = 0;
    cursor = count;
    if (freeSlot >= 0) {
        g_gtos_setting_new_slot_idx_eu = cursor;
        printf("%d : new setting\n", freeSlot);
        list[cursor].flags = 8;
        g_gtos_setting_list_entries_eu[cursor].value = freeSlot;
        g_gtos_setting_compat_flags_eu[cursor] = 3;
        ++count;
        g_gtos_setting_list_ops_eu[0] = 1;
    } else {
        g_gtos_setting_new_slot_idx_eu = 0xffff;
    }
    list[count].flags = 8;
    g_gtos_setting_list_entries_eu[count].value = -2;
    g_gtos_setting_compat_flags_eu[count++] = 2;
    g_gtos_setting_list_menu_eu.count = count;
    if (count >= 5) {
        g_gtos_setting_list_menu_eu.visibleCount = 4;
    } else {
        g_gtos_setting_list_menu_eu.visibleCount = count;
    }
    g_gtos_setting_list_menu_eu.entries = list;
    scroll_menu_reset_gtos((int)&g_gtos_setting_list_menu_eu);
    g_gtos_setting_list_menu_eu.cursor = cursor;
    scroll_menu_sync_previous_gtos((int)&g_gtos_setting_list_menu_eu);
}

struct SettingData;
void setting_delete_slot_eu(struct SettingData *, int);
void scroll_menu_set_selected();
int scroll_menu_poll();

int setting_save_list_input_eu(char *buffer, unsigned short *pad)
{
    int item = -1;
    int result = -1;
    int buttons, cursor, flag;

    if (g_gtos_setting_list_ops_eu[2] > 0) {
        --g_gtos_setting_list_ops_eu[2];
        result = -3;
        if (g_gtos_setting_list_ops_eu[2] == 0) {
            printf("delete<%d>\n", g_gtos_setting_list_menu_eu.cursor);
            setting_delete_slot_eu((struct SettingData *)buffer, g_gtos_setting_list_menu_eu.cursor);
            setting_save_list_build_eu(buffer);
            g_gtos_setting_list_ops_eu[1] = 1;
        }
    } else {
        char *mode = &g_gtos_setting_delete_mode_eu;
        *mode = 0;
        g_gtos_setting_list_ops_eu[2] = 0;
        if ((pad[1] & 0xc00) == 0xc00) {
            *mode = 1;
        }
        buttons = pad[2] | pad[4];
        cursor = g_gtos_setting_list_menu_eu.cursor;
        if (buttons & 0x100) {
            menu_play_sfx(0);
            scroll_menu_set_selected((int)&g_gtos_setting_list_menu_eu, cursor - 10);
        } else if (buttons & 0x200) {
            menu_play_sfx(0);
            scroll_menu_set_selected((int)&g_gtos_setting_list_menu_eu, cursor + 10);
        } else {
            item = scroll_menu_poll(&g_gtos_setting_list_menu_eu, pad);
        }
        if (g_gtos_setting_list_ops_eu[1]) {
            if (item == -2) {
                result = -2;
            } else if (item == -1) {
                result = -3;
            } else {
                flag = g_gtos_setting_compat_flags_eu[item];
                result = -3;
                if (flag == 2) {
                    result = 120;
                } else if (flag == 3) {
                    menu_play_sfx(6);
                } else {
                    g_gtos_setting_list_ops_eu[2] = 16;
                    menu_play_sfx(1);
                }
            }
        } else {
            if (item == -2) {
                result = -2;
            } else if (item != -1) {
                if (g_gtos_setting_compat_flags_eu[item] == 2) {
                    result = 120;
                } else {
                    result = g_gtos_setting_list_entries_eu[item].value;
                }
                printf("select %d\n", result);
            }
        }
    }
    return result;
}
asm("\t.globl\tsetting_save_list_input\nsetting_save_list_input = setting_save_list_input_eu\n");
#endif
