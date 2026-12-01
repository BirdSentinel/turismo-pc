extern char g_gtmain_font_state[];
extern int g_gtmain_font_ot_ptr;
int font_emit_tpage();

int font_set_ot(int ot)
{
    int v1;

    v1 = font_emit_tpage((int)g_gtmain_font_state, ot);
    g_gtmain_font_ot_ptr = v1;
    return v1;
}
