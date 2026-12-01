struct TuneSpriteEntry {
    int f0;
    int f4;
    int f8;
    int fc;
};
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];
void add_sprite_prim(int, int, int, int, int);

void tune_number_sprite_draw(int a0, int a1, int a2, int a3, int a4)
{
    int xy = (a1 & 0xffff) | (a2 << 16);
    struct TuneSpriteEntry *s = &g_gtmain_tuning_digit_and_cursor_sprites[a3];
    add_sprite_prim(a0, xy, s->fc, s->f8, a4);
}
