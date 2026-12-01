void add_sprt(int, int, int, int, int);
void add_draw_mode(int, int);

void draw_menu_background(int a0, int a1, int a2, int a3, unsigned char a4, unsigned char a5)
{
    int c = (a3 & 0xff) | (a4 << 8) | (a5 << 16) | 0x01000000;
    add_sprt(a0, (a1 & 0xffff) | (a2 << 16), 0x3ff00000, 0x00f00100, c);
    add_draw_mode(a0, 684);
    add_sprt(a0, ((a1 + 256) & 0xffff) | (a2 << 16), 0x3ff00000, 0x00f00040, c);
    add_draw_mode(a0, 686);
}
