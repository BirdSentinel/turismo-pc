#include "record_entry.h"

typedef struct { unsigned char data[16]; } Icon;

#ifdef VERSION_EU
extern Icon k_gtmain_license_tier_icons[];
#define TIER_ICONS k_gtmain_license_tier_icons
#else
extern void *k_gtmain_license_tier_icons[];
#define TIER_ICONS k_gtmain_license_tier_icons
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#define SESSION_FMT (g_gtmain_loc_string_block + 0x9a2)
#else
extern char k_gtmain_fmt_session_num[];
#define SESSION_FMT k_gtmain_fmt_session_num
#endif
int license_test_names();
int menu_palette_color_gtmain();
void draw_kanji_string_gtmain();
int kanji_string_width_gtmain();
#if defined(VERSION_US) || defined(VERSION_EU)
void draw_west_label_if_enabled(int arg0, int arg1, int arg2, int arg3);
int west_label_width(int arg0);
#endif
int font_text_width_spaced_gtos_us();
void draw_sprite();
int draw_record_row();
void font_set_face();
void font_set_mode();
void font_set_tint();
int font_print_string();
int crt_sprintf_gtos_alias();

void draw_license_test_records(void *ot, int x, int y, int shade, int index, char *list, RecordEntry *entries)
{
    char text[256];
    int *names;
    int i;
    int rank;
    int row;
    int top;
    int tone;
    int width;
    int indent;
    int half;
    Icon *icons;
    int car;
    int flags;
    int tiers;

    names = (int *)license_test_names();
    font_set_mode(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    half = shade >> 1;
    font_set_tint(menu_palette_color_gtmain(3, half));
#else
    font_set_tint(menu_palette_color_gtmain(3, shade >> 1));
#endif
    font_set_face(2);
    crt_sprintf_gtos_alias(text, SESSION_FMT, index + 1);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x - (font_text_width_spaced_gtos_us(2, text, 0) >> 1), y + 48, text);
    width = west_label_width(names[index]);
    font_set_tint(menu_palette_color_gtmain(6, half));
    draw_west_label_if_enabled(ot, x - (width >> 1), y + 63, names[index]);
#else
    width = (font_text_width_spaced_gtos_us(2, text, 0) >> 1) + 48;
    font_print_string(ot, x - width, y + 50, text);
    indent = (kanji_string_width_gtmain(names[index]) >> 1) - 24;
    draw_kanji_string_gtmain(ot, x - indent, y + 66, names[index]);
#endif

    rank = list[2];
    if (rank >= 0) {
        icons = (Icon *)TIER_ICONS;
        tiers = 3;
        car = -1;
        flags = 1;
        i = 0;
        do {
            top = *(short *)(list + 98 + i * 2);
            tone = (unsigned char)list[i + 26];
            row = tiers - rank;
            if (row <= 0) {
                row = 1;
            }
            draw_sprite(row * 16 + (int)icons, ot, x - 107, top + 6, tone);
            draw_record_row(ot, rank, 8, x - 122, top - 5, tone, &entries[rank], entries[rank].time, car, flags, 0);
            i++;
        } while ((rank = list[i + 2]) >= 0);
    }
}
