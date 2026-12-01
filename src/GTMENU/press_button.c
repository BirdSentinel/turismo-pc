extern int g_gtmenu_press_button_blink_timer;

int menu_font_measure_text(int, char *);
void menu_font_select(int);
void menu_font_set_color(int);
void menu_font_draw_text(int, int, int, char *);

void draw_press_button(int a0)
{
    char *msg = "Press Button";
    int w = menu_font_measure_text(0, msg);
    int x = (640 - w) / 2;
    menu_font_select(0);
    if (g_gtmenu_press_button_blink_timer >= 14) {
        menu_font_set_color(0x00ffffff);
    } else {
        menu_font_set_color(0);
    }
#ifdef VERSION_EU
    menu_font_draw_text(a0, x, 376, msg);
#else
    menu_font_draw_text(a0, x, 360, msg);
#endif
    g_gtmenu_press_button_blink_timer++;
    if (g_gtmenu_press_button_blink_timer >= 28) {
        g_gtmenu_press_button_blink_timer = 0;
    }
}
