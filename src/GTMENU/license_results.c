#include "menu_overlays.h"

extern unsigned short g_gtmenu_cur_page_id;
extern unsigned short g_gtmenu_cur_page_sub_id;
char *license_get_results(int);
void draw_event_trophies(int);
void draw_menu_icon(int, int, int, int);

#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmenu_intl_license_times[];
int license_get_award(int);
void menu_font_select(int);
void menu_font_set_color(int);
void menu_font_draw_text(int, int, int, char *);
char *format_lap_time_us(char *, unsigned int);
#endif

void draw_license_results(int ot)
{
    int count = 0;
    char *results = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    int total_time = 0;
    int license_idx = 0;
    int cleared = 0;
    char show_times = 1;
    unsigned char *records = g_gtmenu_intl_license_times;
#endif
    int x, y;
    int i;

    switch (g_gtmenu_cur_page_id) {
    case 9:
#if defined(VERSION_US) || defined(VERSION_EU)
        cleared = license_get_award(1);
#endif
        results = license_get_results(1);
#if defined(VERSION_US) || defined(VERSION_EU)
        license_idx = 0;
#endif
        count = 8;
        break;
    case 10:
#if defined(VERSION_US) || defined(VERSION_EU)
        cleared = license_get_award(2);
#endif
        results = license_get_results(2);
#if defined(VERSION_US) || defined(VERSION_EU)
        license_idx = 1;
#endif
        count = 8;
        break;
    case 11:
#if defined(VERSION_US) || defined(VERSION_EU)
        cleared = license_get_award(3);
#endif
        results = license_get_results(3);
#if defined(VERSION_US) || defined(VERSION_EU)
        license_idx = 2;
#endif
        count = 8;
        break;
    }

#if defined(VERSION_US) || defined(VERSION_EU)
    if (show_times) {
        y = 58;
        x = 138;
    } else {
        y = 75;
        x = 267;
    }
#ifdef VERSION_EU
    y += 16;
#endif
    for (i = 0; i < count; i++) {
        char grade = results[i];
        int idx = 3 - grade;
        if (show_times) {
            char buf[16];
            if (grade != 0) {
                int *entry;
                draw_menu_icon(ot, (short)x, (short)y, idx + 19);
                entry = (int *)(records + (idx * 28 + i * 224 + license_idx * 1792));
                format_lap_time_us(buf, entry[9]);
                total_time += entry[9];
            } else {
                format_lap_time_us(buf, 0);
            }
            menu_font_set_color(0x808080);
            menu_font_select(0);
            menu_font_draw_text(ot, 500, y + 6, buf);
        }
        if (results[i] != 0) {
            draw_menu_icon(ot, (short)x, (short)y, idx + 19);
        }
        y += 38;
    }
    if (show_times && count != 0) {
        char buf[16];
        menu_font_set_color(0x808080);
        menu_font_select(0);
        if (cleared != 0) {
            format_lap_time_us(buf, total_time);
        } else {
            format_lap_time_us(buf, 0);
        }
        menu_font_draw_text(ot, 500, y + 6, buf);
    }
#else
    x = 267;
    y = 75;
    for (i = 0; i < count; i++) {
        if (results[i] != 0) {
            draw_menu_icon(ot, (short)x, (short)y, 20 - results[i]);
        }
        y += 38;
    }
#endif

    if (g_gtmenu_cur_page_id != 0x297) {
#if defined(VERSION_US) || defined(VERSION_EU)
        x = 110;
#ifdef VERSION_EU
        y = 436;
#else
        y = 412;
#endif
#else
        x = 127;
        y = 410;
#endif
        if (g_gtmenu_cur_page_sub_id == 54) {
            draw_menu_icon(ot, (short)x, (short)y, 0);
        } else if (g_gtmenu_cur_page_sub_id == 55) {
            draw_menu_icon(ot, (short)x, (short)y, 1);
        } else if (g_gtmenu_cur_page_sub_id == 56) {
            draw_menu_icon(ot, (short)x, (short)y, 2);
        }
    }
    draw_event_trophies(ot);
}
