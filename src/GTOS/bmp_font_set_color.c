extern unsigned char g_gtos_font_color_rgb_hi[];

void bmp_font_set_color(unsigned int rgb)
{
    __asm__ volatile ("swl %0, 0(%1)" : : "r"(rgb << 8), "r"(g_gtos_font_color_rgb_hi) : "memory");
}
