int menu_gray_color(int level)
{
    int v1;

    v1 = level & 0xff;
    return v1 | v1 << 8 | v1 << 0x10;
}
asm("\t.globl\tpack_gray_rgb\npack_gray_rgb = menu_gray_color\n");
