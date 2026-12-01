extern char k_gtos_credits_font_gfx_blob[];
extern char g_gtos_font_state[];
int bmp_font_select();
void font_set_code();
void bmp_font_set_color();
void font_upload_atlas();

void font_init_alias(int page)
{
    font_upload_atlas((int)g_gtos_font_state, page, (int)k_gtos_credits_font_gfx_blob);
    bmp_font_select(1);
    font_set_code(0);
    bmp_font_set_color(0x808080);
}
