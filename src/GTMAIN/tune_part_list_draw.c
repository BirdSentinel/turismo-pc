/* Tune part list screen: draws the part menu with the tire compounds or the dyno chart beside it. */
#include "menu_scroll.h"
#include "tune_part_list.h"

/* What the menu draw leaves for each row it drew. */
struct MenuRowLayout {
    char before_shade_padding[26];
    unsigned char shade[9];
    char before_row_y_padding[63];
    short y[9];
    char tail_padding[36];
};

typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char mid_padding[6];
    int w8;
    int wc;
} TuneMenuSpriteInfo;

extern TuneMenuSpriteInfo g_gtmain_tune_part_preview_sprites[];
struct PartLabel {
    short part;
    char *label;
};
extern struct PartLabel g_gtmain_tune_tire_options[];
struct TunePartListMenu;
extern struct TunePartListMenu g_gtmain_tune_part_list_menu;
extern char g_gtmain_tune_part_preview_style[];
extern int *g_gtmain_tune_part_desc_ptrs;
extern unsigned char g_gtmain_tune_part_category_id;
extern struct TunePartList g_gtmain_menu_work_area;

int menu_gray_color();
void scroll_menu_draw();
void tune_help_text_draw();
void tire_compound_draw();
void dyno_chart_draw();
void font_set_face();
void font_set_tint();
void *add_tpage_prim(unsigned int *ot, unsigned short arg1);
void *add_sprite_prim();

#if defined(VERSION_US) || defined(VERSION_EU)
#define LIST_X      160
#define LIST_X_DYNO 120
#else
#define LIST_X      152
#define LIST_X_DYNO 100
#endif

int tune_part_list_draw(int ot, int x, int y, int fb_y, int shade)
{
    struct MenuRowLayout rows;
    struct TunePartList *list;
    int list_x;
    int h;
    int dy;
    int list_y;
    int sprite_shade;
    int i;
    int idx;
    int is_base;
    int c;
    TuneMenuSpriteInfo *sp;

    list_x = x + LIST_X;
    sprite_shade = shade >> 1;
    list = &g_gtmain_menu_work_area;
    h = scroll_menu_height((struct ScrollMenu *)&g_gtmain_tune_part_list_menu);
    if (g_gtmain_tune_part_category_id == 27 || g_gtmain_tune_part_category_id == 35) {
        list_x = x + LIST_X_DYNO;
        dy = h - 126;
        list_y = y - dy;
    } else {
        dy = (h >> 1) - 112;
        list_y = y - dy;
    }
    scroll_menu_draw(ot, &g_gtmain_tune_part_list_menu, list_x, list_y, fb_y, shade, 1, &rows);
    switch (g_gtmain_tune_part_category_id) {
    case 34:
        font_set_face(2);
        for (i = 0; i < 9; i++) {
            font_set_tint(menu_gray_color(rows.shade[i]));
            tire_compound_draw(ot, x + 152, rows.y[i], ((struct ScrollMenuItem *)g_gtmain_tune_tire_options)[i].param);
        }
        break;
    case 27:
        sprite_shade = 0;
    case 35:
        sprite_shade >>= 2;
        if (list->pending < 0) {
            idx = ((struct ScrollMenu *)&g_gtmain_tune_part_list_menu)->selected;
            is_base = (list->measured[idx] == 0);
            list->dyno.curve = list->base_curve;
            dyno_chart_draw(ot, x + 176, y + 80, shade, &list->dyno, shade >> 2,
                          x + 140, y + 138, x + 140, y + 166, 1, is_base);
            if (!is_base) {
                list->dyno.curve = list->part_curve[idx];
                dyno_chart_draw(ot, x + 176, y + 80, shade, &list->dyno, shade,
                              x + 140, y + 138, x + 140, y + 166, 0, 1);
            }
        }
        break;
    }
    c = sprite_shade & 0xff;
    sp = &g_gtmain_tune_part_preview_sprites[g_gtmain_tune_part_preview_style[0]];
    add_sprite_prim(ot, ((x + 180) & 0xffff) | ((y + 80) << 16),
                  sp->wc, sp->w8, c | (c << 8) | (c << 16) | 0x03000000);
    add_tpage_prim((unsigned int *)ot, (signed char)(sp->f1 | 0x20) | 0x200);
    tune_help_text_draw(ot, g_gtmain_tune_part_desc_ptrs[((struct ScrollMenu *)&g_gtmain_tune_part_list_menu)->selected], x, y, shade);
    return 0;
}
