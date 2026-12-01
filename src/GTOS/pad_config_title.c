extern char *g_gtos_opt_page_titles[];
extern int g_gtos_option_subpage_active;
int pack_gray_rgb();
int menu_pulse_rgb();
int draw_text_kerned();
int font_text_width_spaced();
int bmp_font_select();
void bmp_font_set_color();

void draw_pad_config_title(int mode, int screen, int x, int y, int brightness)
{
    int color;
    char *title;

    bmp_font_select(3);
    switch (mode) {
    case 0:
    case 1:
    case 3:
    case 4:
        {
            int result;
            if (*(char *)&g_gtos_option_subpage_active == 0)
                result = menu_pulse_rgb(brightness >> 1);
            else
                result = pack_gray_rgb(brightness >> 2);
            color = result;
        }
        break;
    default:
        {
            int result;
            if (*(char *)&g_gtos_option_subpage_active == 0)
                result = menu_pulse_rgb(brightness >> 1);
            else
                result = pack_gray_rgb(brightness >> 3);
            color = result;
        }
        break;
    }
    bmp_font_set_color(color);
    title = g_gtos_opt_page_titles[mode];
    draw_text_kerned(screen + 4, x - (font_text_width_spaced(3, title, 0) >> 1), y + 0x30, title, 0);
}
