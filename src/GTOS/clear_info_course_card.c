#include "arcade_unlock.h"

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Rect;

typedef struct {
    char data[16];
} ClearInfoSpriteRecord;

#if defined(VERSION_US) || defined(VERSION_EU)
static ClearInfoSpriteRecord s_clear_hdr_sprites_west[7] = {
    { { 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x80, 0x00, 0x25, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x80, 0x0d, 0x27, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x00, 0x1a, 0x64, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x80, 0x1a, 0x65, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x00, 0x27, 0x66, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
};
asm("\t.globl\tk_gtos_clear_info_hdr_sprites\nk_gtos_clear_info_hdr_sprites = s_clear_hdr_sprites_west + 16\n");
#else
static ClearInfoSpriteRecord s_clear_hdr_sprites_jp[1] = {
    { { 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x7c, 0x80, 0x00, 0x0d, 0x00, 0x80, 0x00, 0x0d, 0x00 } },
};
asm("\t.globl\tk_gtos_clear_info_hdr_sprites\nk_gtos_clear_info_hdr_sprites = s_clear_hdr_sprites_jp\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
ClearInfoSpriteRecord k_gtos_clear_info_difficulty_sprites[3] = {
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x90, 0x27, 0xa4, 0x7c, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00,
            0x10, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0xa0, 0x27, 0xa5, 0x7c, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00,
            0x10, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x80, 0x27, 0x67, 0x7c, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00,
            0x10, 0x00,
        },
    },
};
char k_gtos_clear_info_card_badge_sprite[16] = {
    0x19, 0x00, 0x00, 0x00, 0xb0, 0x27, 0xa6, 0x7c, 0x30, 0x00, 0x0c, 0x00, 0x30, 0x00, 0x0c, 0x00,
};
char k_gtos_clear_info_locked_sprite[16] = {
    0x19, 0x00, 0x00, 0x00, 0xe0, 0x27, 0xa7, 0x7c, 0x18, 0x00, 0x20, 0x00, 0x18, 0x00, 0x20, 0x00,
};
ClearInfoSpriteRecord k_gtos_clear_info_course_icon_sprites[8] = {
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x00, 0x34, 0xe4, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x38, 0x34, 0xe5, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x70, 0x37, 0xe6, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0xa8, 0x37, 0xe7, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x00, 0x4c, 0x24, 0x7d, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x38, 0x4c, 0x25, 0x7d, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0x70, 0x4f, 0x26, 0x7d, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
    {
        {
            0x19, 0x00, 0x00, 0x00, 0xa8, 0x4f, 0x27, 0x7d, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00,
            0x18, 0x00,
        },
    },
};
#else
ClearInfoSpriteRecord k_gtos_clear_info_difficulty_sprites[3] = {
    { { 0x19, 0x00, 0x00, 0x00, 0x90, 0x00, 0x26, 0x7c, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0xa0, 0x00, 0x27, 0x7c, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x80, 0x00, 0x25, 0x7c, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00 } },
};
char k_gtos_clear_info_card_badge_sprite[16] = {
    0x19, 0x00, 0x00, 0x00, 0xb0, 0x00, 0x64, 0x7c, 0x30, 0x00, 0x0c, 0x00, 0x30, 0x00, 0x0c, 0x00,
};
char k_gtos_clear_info_locked_sprite[16] = {
    0x19, 0x00, 0x00, 0x00, 0xe0, 0x00, 0x65, 0x7c, 0x18, 0x00, 0x20, 0x00, 0x18, 0x00, 0x20, 0x00,
};
ClearInfoSpriteRecord k_gtos_clear_info_course_icon_sprites[8] = {
    { { 0x19, 0x00, 0x00, 0x00, 0x00, 0x0d, 0x66, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x38, 0x0d, 0x67, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x70, 0x10, 0xa4, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0xa8, 0x10, 0xa5, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x00, 0x25, 0xa6, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x38, 0x25, 0xa7, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0x70, 0x28, 0xe4, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
    { { 0x19, 0x00, 0x00, 0x00, 0xa8, 0x28, 0xe5, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00 } },
};
#endif
extern unsigned char g_gtos_arcade_clear_badges[][4];

int draw_sprite();
void *add_rect_outline();

void clear_info_draw_course_card(int ot, int x, int y, int fade, int idx)
{
    Rect rect;
    Rect coords;
    short rx1 = x + 63;
    short ry1 = y + 47;
    int i, j;
    int tint;

    coords.x0 = x;
    coords.y0 = y;
    coords.x1 = rx1;
    coords.y1 = ry1;
    rect = coords;

    if (arcade_entry_unlocked(idx) == 0) {
        draw_sprite(k_gtos_clear_info_locked_sprite, ot, x + 20, y + 8, fade >> 1);
        tint = fade >> 2;
        add_rect_outline(ot, &rect, ((unsigned char)tint) << 16);
    } else {
        unsigned char *bits;
        int halfFade;
        int dx;
        ClearInfoSpriteRecord *spr;
        do {
            i = 0;
            bits = g_gtos_arcade_clear_badges[idx];
            dx = 8;
            spr = k_gtos_clear_info_difficulty_sprites;
        nextColumn:
            {
                unsigned char *column = bits + i;
                j = 2;
                halfFade = fade >> 1;
                do {
                    if ((*column >> j) & 1) {
                        draw_sprite(&spr[j], ot, x + dx, y + 4, halfFade);
                    }
                    --j;
                } while (j >= 0);
            }
            ++i;
            dx += 16;
            if (i < 3) goto nextColumn;
        } while (0);
        {
            int spriteFade = fade >> 1;
            ClearInfoSpriteRecord *icons;
            draw_sprite(k_gtos_clear_info_card_badge_sprite, ot, x + 8, y + 6, spriteFade);
            icons = k_gtos_clear_info_course_icon_sprites;
            draw_sprite(&icons[idx], ot, x + 4, y + 20, spriteFade);
        }
        tint = fade;
        add_rect_outline(ot, &rect, ((unsigned char)tint) << 16);
    }
}

/* Clear-information screen input: moves between its unlocked items and opens the
   Arcade Mode Ending Movie or GT Hi-Fi. */
#include "clear_information.h"

#include "menu_command.h"
#include "menu_input.h"
#include "game_mode.h"

extern char g_gtos_maker_select_screen[];
extern char g_gtos_exit_screen[];
extern char clear_information_selection[];
extern char clear_information_count[];
extern int g_gtos_active_menu_ctx;
int menu_push_screen(int);
void menu_play_sfx(int);
void arcade_set_screen_colors(int);
void arcade_xa_poll(void);

int clear_information_update(void)
{
    struct InputState *pad = (struct InputState *)g_gtos_active_menu_ctx;
    int result;
    unsigned short buttons;

    arcade_xa_poll();
    result = 0;
    if (pad->active != 0) {
        buttons = pad->pressed | pad->repeated;
        if (clear_information_count[0] > 0) {
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++clear_information_selection[0] >= clear_information_count[0])
                    clear_information_selection[0] = 0;
            }
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--clear_information_selection[0] < 0)
                    clear_information_selection[0] = clear_information_count[0] - 1;
            }
            buttons = pad->pressed;
            if (buttons & 0x6000) {
                switch (clear_information_selection[0]) {
                case 1:
                    menu_play_sfx(4);
                    result = 3;
                    menu_push_screen((int)g_gtos_maker_select_screen);
                    arcade_set_screen_colors(GAME_MODE_HIFI);
                    goto done;
                case 0:
                    menu_play_sfx(4);
                    g_gtos_menu_cmd.command = 2;
                    result = 3;
                    menu_push_screen((int)g_gtos_exit_screen);
                    break;
                }
            }
        }
        if (buttons & 0x9000) {
            menu_play_sfx(2);
            result = 1;
        }
    }
done:
    return result;
}

#include "arcade_bonus.h"

extern char k_gtos_jp_bonus_locked_qmark_str[];
extern char k_gtos_clear_info_hdr_sprites[];
#if defined(VERSION_US) || defined(VERSION_EU)
char k_gtos_clear_info_bonus_sprites[64] = {
    25, 0, 0, 0, 0, 100, 100, 125, 56, 0, 24, 0, 56, 0, 24, 0, 25, 0, 0,
    0, 56, 100, 101, 125, 56, 0, 24, 0, 56, 0, 24, 0, 25, 0, 0, 0, 112, 103,
    102, 125, 56, 0, 24, 0, 56, 0, 24, 0, 25, 0, 0, 0, 168, 103, 103, 125, 56,
    0, 24, 0, 56, 0, 24, 0,
};
#else
char k_gtos_clear_info_bonus_sprites[64] = {
    0x19, 0x00, 0x00, 0x00, 0x38, 0x3d, 0xe7, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00,
    0x19, 0x00, 0x00, 0x00, 0x00, 0x3d, 0xe6, 0x7c, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00,
    0x19, 0x00, 0x00, 0x00, 0x70, 0x40, 0x24, 0x7d, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00,
    0x19, 0x00, 0x00, 0x00, 0xa8, 0x40, 0x25, 0x7d, 0x38, 0x00, 0x18, 0x00, 0x38, 0x00, 0x18, 0x00,
};
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtos_us_selected_language;
#endif

int menu_palette_color(int, int);
int pack_gray_rgb(int);
int menu_pulse_rgb(int);
int draw_text_kerned(int, int, int, int, int);
int font_text_width_spaced(int, int, int);
void clear_info_draw_course_card(int, int, int, int, int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);

extern char k_gtos_jp_bonus_ending_movie_label[];
extern char k_gtos_jp_bonus_gt_hifi_label[];

int clear_information_draw(int ot, int x, int y, int state, int fade)
{
    Rect rect;
    int i;
    int count;
    int alpha;
    int color;
    char *str;
    int pos;

#if defined(VERSION_US) || defined(VERSION_EU)
    draw_sprite((*(unsigned char *)&g_gtos_us_selected_language << 4) + (int)k_gtos_clear_info_hdr_sprites, ot, x + 96, y + 49, fade >> 1);
#else
    draw_sprite((int)k_gtos_clear_info_hdr_sprites, ot, x + 96, y + 49, fade >> 1);
#endif
    for (i = 0; i < 8; i++) {
        int dy = 62;
        if (i >= 4) {
            dy = 112;
        }
        pos = (i & 3) * 72 + 20;
        clear_info_draw_course_card(ot, x + pos, y + dy, fade, i);
    }

    bmp_font_select(2);
    font_set_code(0);

    count = arcade_bonus_maker_count();
    alpha = fade;
    if (count == 0) {
        int dx;
        bmp_font_set_color(pack_gray_rgb(alpha >> 2));
        str = k_gtos_jp_bonus_locked_qmark_str;
        dx = (font_text_width_spaced(2, (int)str, 0) >> 1) - 160;
        draw_text_kerned(ot + 4, x - dx, y + 162, (int)str, 0);
        alpha >>= 1;
    } else {
        for (i = 0; i < count; i++) {
            int base_x = x + 24;
            draw_sprite((int)(k_gtos_clear_info_bonus_sprites + i * 16), ot + 4, (i & 3) * 72 + base_x, y + 159, alpha >> 1);
        }
    }

    {
        short x0 = x + 20;
        short y0 = (pos = y + 162);
        short x1 = x + 299;
        short y1 = y + 179;
        Rect t = { x0, y0, x1, y1 };
        rect = t;
    }
    add_rect_outline(ot, &rect, (alpha & 0xff) << 16);

    alpha = fade;
    if (arcade_ending_unlocked() == 1) {
        if (clear_information_selection[0] == 0) {
            color = menu_pulse_rgb(alpha >> 1);
        } else {
            color = pack_gray_rgb(alpha >> 1);
        }
        str = k_gtos_jp_bonus_ending_movie_label;
    } else {
        color = pack_gray_rgb(alpha >> 2);
        str = k_gtos_jp_bonus_locked_qmark_str;
        alpha >>= 1;
    }
    bmp_font_set_color(color);
    {
        int dx = (font_text_width_spaced(2, (int)str, 0) >> 1) - 160;
        draw_text_kerned(ot + 4, x - dx, y + 182, (int)str, 0);
    }

    {
        short x0 = x + 20;
        short y0 = y + 182;
        short x1 = x + 299;
        short y1 = y + 199;
        Rect t = { x0, y0, x1, y1 };
        rect = t;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        int table;
        /* kept: the plain form compiles differently; cause not established */
        do {
            table = ot;
        } while (0);
        add_rect_outline(table, &rect, menu_palette_color(14, alpha >> 1));
    }
#else
    add_rect_outline(ot, &rect, menu_palette_color(14, alpha >> 1));
#endif

    alpha = fade;
    if (arcade_hifi_unlocked() == 1) {
        if (clear_information_selection[0] == 1) {
            color = menu_pulse_rgb(alpha >> 1);
        } else {
            color = pack_gray_rgb(alpha >> 1);
        }
        str = k_gtos_jp_bonus_gt_hifi_label;
    } else {
        color = pack_gray_rgb(alpha >> 2);
        str = k_gtos_jp_bonus_locked_qmark_str;
        alpha >>= 1;
    }
    bmp_font_set_color(color);
    {
        int dx = (font_text_width_spaced(2, (int)str, 0) >> 1) - 160;
        draw_text_kerned(ot + 4, x - dx, y + 202, (int)str, 0);
    }

    {
        short x0 = x + 20;
        short y0 = y + 202;
        short x1 = x + 299;
        short y1 = y + 219;
        Rect t = { x0, y0, x1, y1 };
        rect = t;
    }
    add_rect_outline(ot, &rect, menu_palette_color(4, alpha >> 1));
    return 0;
}
