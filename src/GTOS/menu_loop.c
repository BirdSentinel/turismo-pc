/* The menu loop: each frame's update and draw of the screen stack and the slide between
 * screens, and the kanji glyph cache the screens draw text through. */
#include <sys/types.h>
#include <stdio.h>
#include "menu_context.h"
signed char g_gtos_ui_pulse_frame = 0;
char g_gtos_menu_overlay_active = 0;
static unsigned int k_gtos_ui_blink_pattern_mask = 0x00FFFFFF;
char g_gtos_ui_blink_phase[4] = { 0, 0, 0, 0 };
extern signed char blink_on;
#if defined(VERSION_US) || defined(VERSION_EU)
short kanji_cache_rect[6] = { 0x180, 0x80, 0x40, 0x80, 0x200, 0 };
#else
short kanji_cache_rect[4] = { 0x180, 0x80, 0x40, 0x80 };
#endif
extern char g_gtmain_shared_kanji_cache[0x830];
asm("\t.comm\tg_gtmain_shared_kanji_cache, 0x830\n");
asm(
    "\t.globl\tblink_on\nblink_on = g_gtos_ui_blink_phase + 1\n"
#if defined(VERSION_US) || defined(VERSION_EU)
    "\t.globl\tg_gtmain_eu_ui_blink_on\ng_gtmain_eu_ui_blink_on = g_gtos_ui_blink_phase + 1\n"
    "\t.globl\tg_gtos_mc_screen_desc\ng_gtos_mc_screen_desc = kanji_cache_rect + 8\n"
    "\t.globl\tg_gtos_mc_screen_flags_hi\ng_gtos_mc_screen_flags_hi = kanji_cache_rect + 9\n"
#endif
);
extern struct MenuContext *g_gtos_active_menu_ctx;
int invoke_callback();
int menu_pop_screen();
void menu_set_footer_mode();
int menu_poll_pads();
static void kanji_cache_disable();
void glyph_cache_init_gtos();
void glyph_cache_set_rect_gtos(void *, short *);
int glyph_cache_flush_gtos(int);
int draw_text_kerned();
int font_text_width_spaced();
unsigned short jis_to_sjis_gtos(unsigned short);
void glyph_draw(void *, unsigned short, void *, unsigned int, unsigned int);

void kanji_cache_init();
void menu_draw_screen();

void menu_draw_frame(void)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int v17;
    int v18;
    int v19;
    int v20;
    int v21;

    v1 = *(char *)&g_gtos_menu_overlay_active;
    v2 = *(int *)(char *)&g_gtos_active_menu_ctx;
    if (v1 != 0) {
        kanji_cache_init();
    }
    v3 = *(char *)(v2 + 0x103);
    switch (v3) {
    case 0:
        v4 = *(int *)(char *)&g_gtos_active_menu_ctx;
        v5 = 0;
        v6 = 0;
        v9 = 0;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 3:
        v7 = (int)(char *)&g_gtos_active_menu_ctx;
        v8 = *(short *)(v2 + 0x108);
        menu_draw_screen(*(int *)v7, 0, 0 - v8, 0);
        v5 = 0;
        v9 = 1;
        v10 = *(short *)(v2 + 0x10c);
        v11 = *(short *)(v2 + 0x108);
        v4 = *(int *)v7;
        v6 = v10 - v11;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 4:
        v12 = (int)(char *)&g_gtos_active_menu_ctx;
        v13 = *(short *)(v2 + 0x108);
        v14 = *(short *)(v2 + 0x10c);
        menu_draw_screen(*(int *)v12, 0, v13 - v14, 1);
        v4 = *(int *)v12;
        v6 = *(short *)(v2 + 0x108);
        v5 = 0;
        v9 = 0;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 1:
        v15 = (int)(char *)&g_gtos_active_menu_ctx;
        v16 = *(short *)(v2 + 0x106);
        menu_draw_screen(*(int *)v15, 0 - v16, 0, 0);
        v6 = 0;
        v9 = 1;
        v17 = *(short *)(v2 + 0x10a);
        v18 = *(short *)(v2 + 0x106);
        v4 = *(int *)v15;
        v5 = v17 - v18;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    case 2:
        v19 = (int)(char *)&g_gtos_active_menu_ctx;
        v20 = *(short *)(v2 + 0x106);
        v21 = *(short *)(v2 + 0x10a);
        menu_draw_screen(*(int *)v19, v20 - v21, 0, 1);
        v6 = 0;
        v4 = *(int *)v19;
        v5 = *(short *)(v2 + 0x106);
        v9 = 0;
        menu_draw_screen(v4, v5, v6, v9);
        return;
    default:
        return;
    }
}

int menu_is_exiting(void)
{
    struct MenuContext *menu;
    int exiting;

    menu = g_gtos_active_menu_ctx;
    if (menu->pad == 0) {
        exiting = 0;
    } else {
        exiting = (menu->exiting != 0) << 1;
    }
    return exiting;
}

void menu_slide_start(signed char slide)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    switch (menu->slide) {
    case MENU_SCREEN_SLIDE_NONE:
        menu->slide_x = menu->width;
        break;
    case MENU_SCREEN_SLIDE_RIGHT:
        switch (slide) {
        case MENU_SCREEN_SLIDE_RIGHT:
            menu->slide_x = menu->width;
            break;
        case MENU_SCREEN_SLIDE_LEFT:
            menu->slide_x = 320 - menu->slide_x;
            break;
        }
        break;
    case MENU_SCREEN_SLIDE_LEFT:
        switch (slide) {
        case MENU_SCREEN_SLIDE_RIGHT:
            menu->slide_x = 320 - menu->slide_x;
            break;
        case MENU_SCREEN_SLIDE_LEFT:
            menu->slide_x = menu->width;
            break;
        }
        break;
    }
    if (slide == MENU_SCREEN_SLIDE_DOWN) { menu->slide_y = menu->height; } else if (slide == MENU_SCREEN_SLIDE_UP) { menu->slide_y = menu->height; }
    menu->slide = slide;
}


static void menu_slide_step(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    int slide = menu->slide;
    if (slide <= MENU_SCREEN_SLIDE_NONE) {
        return;
    }
    if (slide < MENU_SCREEN_SLIDE_DOWN) {
        menu->slide_x -= menu->step_x;
        if (menu->slide_x < 0) {
            menu->slide = MENU_SCREEN_SLIDE_NONE;
        }
    } else if (slide <= MENU_SCREEN_SLIDE_UP) {
        menu->slide_y -= menu->step_y;
        if (menu->slide_y < 0) {
            menu->slide = MENU_SCREEN_SLIDE_NONE;
        }
    }
}

int menu_update_frame(void)
{
    int v1;
    unsigned char v2;
    unsigned char v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    unsigned short v12;
    int v13;
    int v14;
    int v15;
    int v16;

    v1 = g_gtos_active_menu_ctx;
    kanji_cache_disable();
    menu_set_footer_mode(4);
    v2 = *(unsigned char *)(char *)&g_gtos_ui_pulse_frame;
    *(char *)(char *)&g_gtos_ui_pulse_frame = v2 + 1;
    if ((unsigned char)(v2 << 0x18 >> 0x18 < 0x10) == 0) {
        *(char *)(char *)&g_gtos_ui_pulse_frame = 0;
    }
    v3 = *(unsigned char *)g_gtos_ui_blink_phase;
    *(char *)g_gtos_ui_blink_phase = v3 + 1;
    if ((unsigned char)(v3 << 0x18 >> 0x18 < 0x20) == 0) {
        *(char *)g_gtos_ui_blink_phase = 0;
    }
    v4 = *(char *)g_gtos_ui_blink_phase;
    *(char *)&blink_on = (char)((unsigned int)k_gtos_ui_blink_pattern_mask >> v4 & 1);
    v5 = *(char *)(v1 + 0x103);
    if (v5 != 0) {
        menu_slide_step();
    }
    if (menu_poll_pads() == 0) {
        v6 = 0;
        return v6;
    }
    if ((unsigned char)((unsigned int)(*(unsigned char *)(v1 + 0x103) - 0x3) < 2) != 0) {
        *(char *)v1 = 0;
        *(char *)(v1 + 1) = 0;
        v7 = 0;
    } else {
        v7 = 1;
        *(char *)v1 = 1;
        *(char *)(v1 + 1) = 1;
    }
    v8 = *(char *)(v1 + 0x100);
    v9 = *(int *)((v8 << 2) + v1 + 0xc0);
    v10 = invoke_callback(*(int *)(v9 + 8));
    if (v7 != 0) {
        switch (v10) {
        case 0:
            v11 = *(char *)v9;
            v12 = *(unsigned short *)(v1 + 6);
            v6 = 1;
            if (v11 != 1) {
                return v6;
            }
            if ((v12 & 8) == 0) {
                v6 = 1;
                return v6;
            }
            *(char *)(v1 + 0x101) = 1;
            break;
        case 6:
            *(int *)(v1 + 0xbc) = v9;
            v13 = 2;
            menu_slide_start(v13);
            break;
        case 5:
            *(int *)(v1 + 0xbc) = v9;
            v13 = 1;
            menu_slide_start(v13);
            break;
        case 7:
            *(char *)(v1 + 0x101) = 1;
            printf((int)"menu escape com.\n");
            v6 = 1;
            return v6;
        case 1:
            if (menu_pop_screen() < 0) {
                *(char *)(v1 + 0x101) = 1;
            } else {
                v14 = *(char *)(v1 + 0x100);
                invoke_callback(*(int *)(*(int *)((v14 << 2) + v1 + 0xc0) + 0x14));
            }
            *(int *)(v1 + 0xbc) = v9;
            v13 = 3;
            menu_slide_start(v13);
            break;
        case 2:
            if (menu_pop_screen() < 0) {
                *(char *)(v1 + 0x101) = 1;
            }
            if (menu_pop_screen() < 0) {
                *(char *)(v1 + 0x101) = 1;
            } else {
                v15 = *(char *)(v1 + 0x100);
                invoke_callback(*(int *)(*(int *)((v15 << 2) + v1 + 0xc0) + 0x14));
            }
            *(int *)(v1 + 0xbc) = v9;
            v13 = 3;
            menu_slide_start(v13);
            break;
        case 3:
            v16 = *(char *)(v1 + 0x100);
            *(int *)(v1 + 0xbc) = v9;
            invoke_callback(*(int *)(*(int *)((v16 << 2) + v1 + 0xc0) + 0x10));
            v13 = 4;
            menu_slide_start(v13);
            break;
        }
    }
    v6 = 1;
    return v6;
}

int menu_screen_noop(void)
{
    return 0;
}

void kanji_cache_flush(void)
{
    if (g_gtos_menu_overlay_active) {
        glyph_cache_flush_gtos((int)g_gtmain_shared_kanji_cache);
    }
}

void kanji_cache_init(void)
{
    char *cache;

    cache = g_gtmain_shared_kanji_cache;
    glyph_cache_init_gtos(cache);
    *(char **)(g_gtmain_shared_kanji_cache + 12) = g_gtmain_shared_kanji_cache + 48;
    *(char **)(g_gtmain_shared_kanji_cache + 4) = g_gtmain_shared_kanji_cache + 48;
    *(char **)cache = g_gtmain_shared_kanji_cache + 2096;
    *(short *)(g_gtmain_shared_kanji_cache + 24) = 0x114;
    *(short *)(g_gtmain_shared_kanji_cache + 26) = 0x220;
    glyph_cache_set_rect_gtos(cache, kanji_cache_rect);
    *(int *)(g_gtmain_shared_kanji_cache + 36) = 0x02c0c0c0;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_kanji_string(void *ot, int x, int y, unsigned char *str)
{
    unsigned int ch;

    if (g_gtos_menu_overlay_active != 1) {
        return;
    }
    while ((ch = *str) != 0) {
        ch = (ch << 8) | str[1];
        str += 2;
        glyph_draw(g_gtmain_shared_kanji_cache, jis_to_sjis_gtos(ch & 0x7f7f), ot, (x & 0xffff) | (y << 16), 0x000c000c);
        x += 12;
    }
}
#else
void draw_kanji_string_west(int ot, int x, int y, int text)
{
    if (g_gtos_menu_overlay_active == 1) {
        draw_text_kerned(ot, x, y + 2, text, 0);
    }
}

asm("\t.globl\tdraw_kanji_string\ndraw_kanji_string = draw_kanji_string_west\n");
#endif

static void draw_mixed_sjis_string(void *ot, int x, int y, unsigned char *str)
{
    char text[2];
    unsigned int c;
    int size, row;

    if (g_gtos_menu_overlay_active == 1) {
        text[1] = 0;
        c = *str;
        if (c != 0) {
            row = y << 16;
            size = 0xc000c;
            do {
                /* a Shift-JIS lead byte: 0x80-0x9F or 0xE0-0xFF */
                if ((unsigned char)((c ^ 0xa0) - 0x20) < 0x40) {
                    c = (c << 8) | str[1];
                    glyph_draw(g_gtmain_shared_kanji_cache, c, ot, (x & 0xffff) | row, size);
                    x += 12;
                    str += 2;
                } else {
                    text[0] = c;
                    draw_text_kerned(ot, x, y + 2, text, 0);
                    x += 8;
                    ++str;
                }
                c = *str;
            } while (c != 0);
        }
    }
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
int kanji_string_width(unsigned char *text)
{
    int width;

    width = 0;
    if (*text != 0) {
        do {
            text += 2;
            width += 12;
        } while (*text != 0);
    }
    return width;
}
#else
int kanji_string_width_west(int text)
{
    return font_text_width_spaced(2, text, 0);
}

asm("\t.globl\tkanji_string_width\nkanji_string_width = kanji_string_width_west\n");
#endif

void kanji_cache_enable(void)
{
    g_gtos_menu_overlay_active = 1;
}

static void kanji_cache_disable(void)
{
    g_gtos_menu_overlay_active = 0;
}
