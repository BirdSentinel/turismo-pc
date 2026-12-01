/* Option screen: draw handler; lays out the option menu, draws the shown pages and the window. */
#include "menu_list.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtos_opt_page_carousel_jp[];
void draw_menu_background();
void option_draw_page();
void menu_list_draw();
void font_set_code();

int option_screen_draw(int screen, int x, int y, int state, int brightness)
{
    struct Info shown;
    int page;
    int page_x;
    char next;
    int next_x;

    font_set_code(0);
    menu_list_draw(&shown, screen + 8, g_gtos_opt_page_carousel_jp, x + 0xa0, y + 0x3d, brightness, 1);
    page = shown.current;
    page_x = shown.x;
    option_draw_page(page, screen, page_x, y, state, shown.alpha);
    next = shown.previous;
    if (next >= 0) {
        next_x = shown.prev_x;
        option_draw_page(next, screen, next_x, y, state, shown.prev_alpha);
    }
    draw_menu_background(screen + 0x3e80, x, y, brightness, brightness, brightness);
    return 0;
}
#else
void draw_menu_background();
void font_set_code();
extern char g_gtos_opt_page_carousel_west[];
void option_draw_page();
void menu_list_draw();

int option_screen_draw_west(int screen, int x, int y, int state, int brightness)
{
    struct Info shown;
    int page;
    int page_x;
    char next;
    int next_x;
    int color;

    font_set_code(0);
    menu_list_draw(&shown, screen + 8, g_gtos_opt_page_carousel_west, x + 0xa0, y + 0x3d, brightness, 1);
    page = shown.current;
    page_x = shown.x;
    option_draw_page(page, screen, page_x, y, state, shown.alpha);
    next = shown.previous;
    if (next >= 0) {
        next_x = shown.prev_x;
        option_draw_page(next, screen, next_x, y, state, shown.prev_alpha);
    }
    draw_menu_background(screen + 0x3e80, x, y, color, color, color);
    return 0;
}
#endif
