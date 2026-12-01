#include "texture_sprite.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include "scroll_menu.h"

typedef struct {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
} MenuLayout;

extern TextureSprite g_gtos_arcade_maker_sprites_us[12];
extern unsigned char g_gtos_us_selected_language;
int menu_pulse_channel(int, int);
void scroll_menu_draw(int, void *, int, int, int, int, int, int);
void draw_sprite_scaled();

void battle_2p_maker_draw(void *menu, int ot, int x, int y, int state, int brightness)
{
    MenuLayout layout;
    int i;
    int idx;

    scroll_menu_draw(ot, menu, x, y, state, brightness, 1, (int)&layout);
    if (g_gtos_us_selected_language == 0) {
        i = 0;
        idx = layout.idx[0];
        while (idx >= 0) {
            if (idx == 1) {
                int scale = ((struct ScrollMenu *)menu)->items[1].param;
                int left = (g_gtos_arcade_maker_sprites_us[0].w * scale) >> 7;
                int right = (g_gtos_arcade_maker_sprites_us[11].w * scale) >> 7;
                int alpha = layout.alpha[i];

                if (((struct ScrollMenu *)menu)->selected == 1)
                    alpha = menu_pulse_channel(0, alpha);
                draw_sprite_scaled(&g_gtos_arcade_maker_sprites_us[0], ot + 4, layout.x[i] - ((left + right) >> 1), layout.y[i], alpha,
                              ((struct ScrollMenu *)menu)->items[1].param);
                draw_sprite_scaled(&g_gtos_arcade_maker_sprites_us[11], ot + 4, layout.x[i] - ((right - left) >> 1), layout.y[i], alpha,
                              ((struct ScrollMenu *)menu)->items[1].param);
            }
            idx = layout.idx[++i];
        }
    }
}
#endif
