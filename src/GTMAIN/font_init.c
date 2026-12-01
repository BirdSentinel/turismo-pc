extern char k_gtmain_font_atlas_blob_jp[];
extern char g_gtmain_font_state[];
int font_set_face();
void font_set_mode();
int font_set_tint();
void font_upload_sheet();

void font_init_alias(int page)
{
    font_upload_sheet((int)(char *)&g_gtmain_font_state, page, (int)k_gtmain_font_atlas_blob_jp);
    font_set_face(1);
    font_set_mode(0);
    font_set_tint(0x808080);
}
