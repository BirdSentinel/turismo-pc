extern int g_gtmenu_kanji_font_gpu_code;
extern int g_gtmenu_ascii_font_gpu_code;

static void menu_font_set_prim_code(int prim_flags)
{
    int v1;

    v1 = prim_flags | 0x64;
    *(char *)&g_gtmenu_ascii_font_gpu_code = v1;
    *(char *)&g_gtmenu_kanji_font_gpu_code = v1;
}
