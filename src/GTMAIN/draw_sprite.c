/* Sprite drawing: one TextureSprite as an unscaled SPRT with its texture page. */
#include "texture_sprite.h"

void *add_tpage_prim();
void *add_sprite_prim();

void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, unsigned char shade)
{
    add_sprite_prim(ot, x & 0xffff | y << 16, sprite->uvclut, sprite->wh, shade | shade << 8 | shade << 16 | 0x1000000);
    add_tpage_prim(ot, (unsigned short)sprite->tpage | 0x220);
}
