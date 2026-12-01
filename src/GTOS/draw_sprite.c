/* Sprite drawing: one TextureSprite as an unscaled SPRT with its texture page. */
#include "texture_sprite.h"

int add_draw_mode();
void add_sprt();

void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, unsigned char shade)
{
    add_sprt(ot, x & 0xffff | y << 16, sprite->uvclut, sprite->wh, shade | shade << 8 | shade << 16 | 0x1000000);
    add_draw_mode(ot, (unsigned short)sprite->tpage | 0x220);
}
