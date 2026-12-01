/* Option screen: the screen's table and its View Status page (view position, chase view, course map, view volume). */
#include "options.h"
extern char *g_gtos_opt_on_off_labels[];
extern char *g_gtos_opt_view_pos_labels_jp[];
extern char *g_gtos_opt_chase_view_labels_jp[];
extern char *g_gtos_opt_view_vol_cfg_jp[];
extern char k_gtos_jp_opt_view_status_label[];
extern char g_gtos_strings_jp[];
int option_screen_update(void);
int option_screen_draw();
int option_screen_enter(void);
void menu_screen_noop(void);
void *g_gtos_options_screen[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1408, (void *)option_screen_update, (void *)option_screen_draw,
    (void *)option_screen_enter, (void *)menu_screen_noop, (void *)0x10,
};

extern char g_gtos_options_ptr[];
int menu_palette_color();
int option_view_volume_index();
int option_draw_choice_row();
int draw_text_kerned();
int bmp_font_select();
void bmp_font_set_color();

int option_draw_view_page(int screen, int x, int unused, int brightness, short *layout)
{
    struct Options **options = (struct Options **)g_gtos_options_ptr;

    bmp_font_select(2);
    bmp_font_set_color(menu_palette_color(2, brightness >> 1));
    draw_text_kerned(screen, x - 141, layout[49] - 16, k_gtos_jp_opt_view_status_label, 0);
    option_draw_choice_row(screen, x, layout[49], g_gtos_opt_view_pos_labels_jp, (*options)->view_position, 2, brightness);
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_chase_view_labels_jp, (*options)->chase_view, 3, brightness);
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_on_off_labels, (*options)->course_map, 2, brightness);
    return option_draw_choice_row(screen, x, layout[52], g_gtos_opt_view_vol_cfg_jp, option_view_volume_index((*options)->view_volume), 3, brightness);
}
