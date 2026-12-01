#include "setting.h"

typedef union {
    struct { short x0, y0, x1, y1; } s;
    unsigned int words[2];
} RecordLine;

extern struct SettingEntry *g_gtos_setting_records_ptr;
extern signed char g_gtos_setting_delete_anim;
extern char k_gtmain_empty_text_label[];
extern char k_gtmain_eu_mc_new_file_label[];
extern char k_gtmain_eu_mc_exit_label[];
extern char k_gtmain_mc_slot_number_fmt[];
int get_car_name_stub();
int menu_pulse_channel(int, int);
int pack_gray_rgb(int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void bmp_font_select(int);
void bmp_font_set_color(unsigned int);
int font_string_width_gtos(int, char *);
int bmp_font_draw_string(int, int, int, int);
void *add_rect_outline();
int crt_sprintf_gtos_alias(char *, const char *, ...);

extern int get_car_name_stub();
extern int pack_gray_rgb();
extern int menu_pulse_channel();
extern void * add_draw_mode();
extern void * add_rect_f4();
extern void bmp_font_select();
extern void bmp_font_set_color();
extern int font_string_width_gtos();
extern int bmp_font_draw_string();
extern void *add_rect_outline();
extern int crt_sprintf_gtos_alias();
void setting_list_draw_row(int ot, int x, int y, int brightness, int slot,
                   int dim, int highlight, int alternate)
{
    RecordLine rect;
    char number[32] = { 0 };
    RecordLine bounds;
    char *car;
    char *name;
    int nameY, left;
    int background = brightness;

    if (dim < 0) {
        brightness = background >> 1;
        background >>= 2;
    }
    if (g_gtos_setting_delete_anim && (highlight & 1)) {
        int step = 16 - g_gtos_setting_delete_anim;
        x += step * 16;
        brightness -= brightness * step / 16;
    }
    switch (slot) {
    case -2:
        name = k_gtmain_eu_mc_exit_label;
        { car = k_gtmain_empty_text_label; left = x - (font_string_width_gtos(2, name) >> 1); nameY = y + 4; break; }
    case -1:
        name = k_gtmain_eu_mc_new_file_label;
    
        car = k_gtmain_empty_text_label;
        left = x - (font_string_width_gtos(2, name) >> 1);
        nameY = y + 4;
        break;
    default:
        left = x - 136;
        name = g_gtos_setting_records_ptr[slot].name;
        nameY = y;
        car = (char *)get_car_name_stub(*(unsigned short *)((struct SettingEntry *)name)->data & 0xfff);
        crt_sprintf_gtos_alias(number, k_gtmain_mc_slot_number_fmt, slot + 1);
        break;
    }
    if (highlight) {
        int fade = menu_pulse_channel(0, brightness);
        int red, green;
        {
            short x0 = x - 144;
            short y0 = y - 1;
            short x1 = x + 143;
            short y1 = y + 28;
            bounds.s.x0 = x0;
            bounds.s.y0 = y0;
            bounds.s.x1 = x1;
            bounds.s.y1 = y1;
            rect = bounds;
        }
        red = (((fade * 63) >> 7) + 127) & 255;
        green = (((fade * 127) >> 7) + 127) & 255;
        add_rect_outline(ot, &rect, red | (green << 8) |
                        (green << 16) | 0x02000000);
    }
    bmp_font_set_color(pack_gray_rgb(brightness));
    bmp_font_select(2);
    bmp_font_draw_string(ot, left, nameY, (int)name);
    bmp_font_select(1);
    bmp_font_draw_string(ot, left + 4, y + 18, (int)number);
    if (!alternate) {
        bmp_font_set_color((unsigned char)(brightness >> 2) |
                      ((unsigned char)(brightness >> 1) << 8) |
                      ((unsigned char)brightness << 16));
    } else {
        bmp_font_set_color((unsigned char)brightness |
                      ((unsigned char)(brightness >> 1) << 8) |
                      ((unsigned char)(brightness >> 2) << 16));
    }
    font_string_width_gtos(1, car);
    bmp_font_draw_string(ot, left + 52, y + 18, (int)car);
    {
        short x0 = x - 144;
        short y0 = y;
        short x1 = x + 143;
        short y1 = y + 27;
        bounds.s.x0 = x0;
        bounds.s.y0 = y0;
        bounds.s.x1 = x1;
        bounds.s.y1 = y1;
        rect = bounds;
    }
    if (!alternate) {
        add_rect_f4((unsigned int *)ot, rect.words, ((unsigned char)((background * 79) >> 7) << 8) |
                       ((unsigned char)((background * 95) >> 7) << 16) | 0x02000000);
    } else {
        add_rect_f4((unsigned int *)ot, rect.words, (unsigned char)((background * 79) >> 7) |
                       ((unsigned char)((background * 47) >> 7) << 8) | 0x02000000);
    }
    add_draw_mode((unsigned int *)ot, 544);
}
