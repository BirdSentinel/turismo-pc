extern char g_gtos_font_state[];
extern int g_gtos_font_ot_tail;
int add_tpage();

void font_set_ot(int ot)
{
    g_gtos_font_ot_tail = add_tpage((int)g_gtos_font_state, ot);
}
