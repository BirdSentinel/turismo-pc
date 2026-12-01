void add_sprite_prim(int, int, int, int, int);
void add_tpage_prim(int, int);

void draw_full_screen_image(int a0, int a1, int a2, unsigned char a3, unsigned char a4, unsigned char a5)
{
    int x0 = (a1 & 0xffff) | (a2 << 16);
    int col = a3 | (a4 << 8) | (a5 << 16) | 0x01000000;
    add_sprite_prim(a0, x0, 0x7fd80000, 0x00f00100, col);
    add_tpage_prim(a0, 695);
    add_sprite_prim(a0, ((a1 + 256) & 0xffff) | (a2 << 16), 0x7fd80000, 0x00f00040, col);
    add_tpage_prim(a0, 697);
}
