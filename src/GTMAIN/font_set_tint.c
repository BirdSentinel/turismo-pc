extern unsigned char g_gtmain_font_color_hi_bytes[];

void font_set_tint(unsigned int rgb)
{
    __asm__ volatile ("swl %0, 0(%1)" : : "r"(rgb << 8), "r"(g_gtmain_font_color_hi_bytes) : "memory");
}
asm("\t.globl\tbmp_font_set_color\nbmp_font_set_color = font_set_tint\n");
