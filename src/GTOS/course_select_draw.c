/* Arcade course select: draws the course list and the selected course's card and picture,
   with the course movie's frame when one is showing. */
#include "menu_list.h"
#include "texture_sprite.h"

extern char g_gtos_course_list_normal_jp[];
extern char g_gtos_course_list_hifi_jp[];
extern char g_gtos_arcade_bonus_course_sprs[];
extern char g_gtos_arcade_course_sprs[];
extern signed char g_gtos_menu_cmd_mode;
void course_draw_card();
int course_movie_shown_buf(void);
void draw_sprite();
void menu_list_draw(struct Info *, int, struct MenuList *, int, int, int, int);
void *add_draw_mode();
void *add_sprt();

int course_select_draw(int ot, int x, int y, int fb_y, int fade)
{
    int y_off;
    struct MenuList *list;
    TextureSprite *sprites;
    int parity;
    int mode;
    struct Info info;
    int alpha;
    int shown;
    int card_ot;

    y_off = 0;
    list = (struct MenuList *)g_gtos_course_list_normal_jp;
    sprites = (TextureSprite *)g_gtos_arcade_course_sprs;
#if defined(VERSION_US) || defined(VERSION_EU)
    parity = 36;
#else
    parity = 35;
#endif
    mode = g_gtos_menu_cmd_mode;
    if (mode != 2) {
        if (mode == 6) {
            list = (struct MenuList *)g_gtos_course_list_hifi_jp;
            sprites = (TextureSprite *)g_gtos_arcade_bonus_course_sprs;
#if defined(VERSION_US) || defined(VERSION_EU)
            parity = 44;
#else
            parity = 43;
#endif
        }
    } else {
        y_off = 16;
    }
    menu_list_draw(&info, ot, list, x + 160, y + 62, fade, 1);
    if (info.previous >= 0) {
        alpha = info.prev_alpha >> 1;
        course_draw_card(ot, info.prev_x, y, alpha, info.previous, 0, y_off, parity);
        draw_sprite(&sprites[info.previous], ot, info.prev_x - 144, y + 84 + y_off, alpha);
    }
    alpha = info.alpha >> 1;
    shown = course_movie_shown_buf();
    card_ot = ot + 4;
    course_draw_card(card_ot, info.x, y, alpha, info.current, shown < 0, y_off, parity);
    draw_sprite(&sprites[info.current], card_ot, info.x - 144, y + 84 + y_off, alpha);
    if (shown >= 0) {
        add_sprt(card_ot, (info.x - 16) & 0xffff | (y + 88 + y_off) << 16, shown << 15 & 0x8000 | 0x3ff00000, 0x5000a0, 0);
        add_draw_mode(card_ot, 0x327);
    }
    return 0;
}
