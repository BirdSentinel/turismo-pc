extern int g_gtos_font_prim_code;

void font_set_code(int code)
{
    *(char *)&g_gtos_font_prim_code = (char)(code | 0x64);
}
