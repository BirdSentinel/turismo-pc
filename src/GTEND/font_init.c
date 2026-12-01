/* Unpacks the credits font into texture page `page`, then selects font 1 with no
   sprite flags in neutral grey. */
extern char k_gtend_credits_gfx_blob[];
extern char g_gtend_font[];
void font_select();
void font_set_prim_flags();
void font_set_color();
void font_load_atlas();

void font_init_alias(int page)
{
    font_load_atlas((int)g_gtend_font, page, (int)k_gtend_credits_gfx_blob);
    font_select(1);
    font_set_prim_flags(0);
    font_set_color(0x808080);
}
