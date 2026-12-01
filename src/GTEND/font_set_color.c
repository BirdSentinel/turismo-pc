/* Sets the glyph sprite's r, g, b (0xBBGGRR) without touching its GPU code byte. */
extern unsigned char g_gtend_font_color[];

void font_set_color(unsigned int rgb)
{
    __asm__ volatile ("swl %0, 0(%1)" : : "r"(rgb << 8), "r"(g_gtend_font_color + 2) : "memory");
}
