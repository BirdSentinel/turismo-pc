/* Option screen: the first page, 2 Player Battle (laps, tire damage, handicap), Sound and Analog Controller. */
#include "options.h"
extern char *g_gtos_opt_on_off_labels[];
extern char *g_gtos_opt_tire_damage_labels[];
extern char *g_gtos_opt_handicap_labels[];
extern char *g_gtos_opt_2p_laps_labels[];
extern char g_gtos_options_ptr[];
int menu_palette_color();
int pack_gray_rgb();
int option_draw_choice_row();
int draw_text_kerned();
int bmp_font_select();
void bmp_font_set_color();

extern char k_gtos_str_2p_battle_jp[];
extern char k_gtos_jp_opt_sound_label[];
extern char k_gtos_jp_opt_analog_ctrl_label[];
#if defined(VERSION_US) || defined(VERSION_EU)
void options_meter_bar_draw();
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout, int selected)
{
    int half;
    int headingX;
    int valueX;
    int option;
    char *heading;

    bmp_font_select(2);
    half = brightness >> 1;
    bmp_font_set_color(menu_palette_color(14, half));
    headingX = x - 141;
    draw_text_kerned(screen, headingX, layout[49] - 16, k_gtos_str_2p_battle_jp, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->laps;
    valueX = x + 40;
    bmp_font_set_color(pack_gray_rgb(half));
    draw_text_kerned(screen, valueX, layout[49], g_gtos_opt_2p_laps_labels[option], 0);
    option = (*(struct Options **)g_gtos_options_ptr)->tire_damage;
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_tire_damage_labels, option, 3, brightness, selected == 1);
    option = (*(struct Options **)g_gtos_options_ptr)->handicap;
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_handicap_labels, option, 3, brightness, selected == 2);
    bmp_font_select(2);
    bmp_font_set_color(menu_palette_color(4, half));
    heading = k_gtos_jp_opt_sound_label;
    draw_text_kerned(screen, headingX, layout[52] - 16, heading, 0);
    options_meter_bar_draw(screen, valueX, layout[52], brightness, (*(struct Options **)g_gtos_options_ptr)->music);
    options_meter_bar_draw(screen, valueX, layout[53], brightness, (*(struct Options **)g_gtos_options_ptr)->effect);
    bmp_font_select(2);
    bmp_font_set_color(menu_palette_color(5, half));
    draw_text_kerned(screen, headingX, layout[54] - 16, heading + 44, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->vibration;
    option_draw_choice_row(screen, x, layout[54], g_gtos_opt_on_off_labels, option, 2, brightness, selected == 5);
}
#else
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout)
{
    int half;
    int headingX;
    int option;

    bmp_font_select(2);
    half = brightness >> 1;
    bmp_font_set_color(menu_palette_color(14, half));
    headingX = x - 141;
    draw_text_kerned(screen, headingX, layout[49] - 16, k_gtos_str_2p_battle_jp, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->laps;
    bmp_font_set_color(pack_gray_rgb(half));
    draw_text_kerned(screen, x, layout[49], g_gtos_opt_2p_laps_labels[option], 0);
    option = (*(struct Options **)g_gtos_options_ptr)->tire_damage;
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_tire_damage_labels, option, 3, brightness);
    option = (*(struct Options **)g_gtos_options_ptr)->handicap;
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_handicap_labels, option, 3, brightness);
    bmp_font_select(2);
    bmp_font_set_color(menu_palette_color(4, half));
    draw_text_kerned(screen, headingX, layout[52] - 16, k_gtos_jp_opt_sound_label, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->music;
    option_draw_choice_row(screen, x, layout[52], g_gtos_opt_on_off_labels, option, 2, brightness);
    option = (*(struct Options **)g_gtos_options_ptr)->effect;
    option_draw_choice_row(screen, x, layout[53], g_gtos_opt_on_off_labels, option, 2, brightness);
    bmp_font_select(2);
    bmp_font_set_color(menu_palette_color(5, half));
    draw_text_kerned(screen, headingX, layout[54] - 16, k_gtos_jp_opt_analog_ctrl_label, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->vibration;
    option_draw_choice_row(screen, x, layout[54], g_gtos_opt_on_off_labels, option, 2, brightness);
}
#endif
