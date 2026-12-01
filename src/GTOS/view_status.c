/* Option screen, Western builds: the View Status page (view position, chase view, course map, view volume). */
#if defined(VERSION_US) || defined(VERSION_EU)
#include "options.h"

extern char g_gtos_opt_on_off_labels_west[];
extern char g_gtos_opt_view_pos_labels_west[];
extern char g_gtos_opt_chase_view_labels_west[];
extern char g_gtos_opt_view_vol_cfg_west[28];
extern char g_gtos_view_status_heading_str[];
extern char g_gtos_active_options_ptr[];
int menu_palette_color();
int option_view_volume_index();
int option_draw_choice_row();
int draw_text_kerned();
void bmp_font_select();
void bmp_font_set_color();

int option_draw_view_page_west(int screen, int x, int unused, int brightness, short *layout, int selected)
{
    struct Options **options = (struct Options **)g_gtos_active_options_ptr;

    bmp_font_select(2);
    bmp_font_set_color(menu_palette_color(2, brightness >> 1));
    draw_text_kerned(screen, x - 141, layout[49] - 16, g_gtos_view_status_heading_str, 0);
    option_draw_choice_row(screen, x, layout[49], g_gtos_opt_view_pos_labels_west, (*options)->view_position, 3, brightness, selected == 0);
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_chase_view_labels_west, (*options)->chase_view, 3, brightness, selected == 1);
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_on_off_labels_west, (*options)->course_map, 2, brightness, selected == 2);
    return option_draw_choice_row(screen, x, layout[52], g_gtos_opt_view_vol_cfg_west, option_view_volume_index((*options)->view_volume), 3, brightness, selected == 3);
}
#endif
