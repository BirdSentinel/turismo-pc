/* Sets the GPU code of the font's glyph sprites: a textured sprite (0x64)
   plus the flags (2 semi-transparent, 1 raw texture). */

extern unsigned char g_gtend_font_color[];

void font_set_prim_flags(int flags)
{
    g_gtend_font_color[3] = flags | 0x64;
}
