#if defined(VERSION_US) || defined(VERSION_EU)
extern signed char g_gtmain_gamefont_loaded_page;
extern char g_gtmain_font_state[];

int cd_load_file_retry(int, int, int, int);
void font_upload_sheet();
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);

#ifdef VERSION_US
void font_load_gamefont_us(int page)
#else
void font_load_gamefont_eu(int page)
#endif
{
    char buffer[0x8000];
    int data;

    if (g_gtmain_gamefont_loaded_page != page) {
        data = cd_load_file_retry((int)"gamefont.dat", (int)buffer, sizeof(buffer), 0);
        g_gtmain_gamefont_loaded_page = page;
        font_upload_sheet(g_gtmain_font_state, (unsigned int)(signed char)page, (void *)data);
        font_set_face(1);
        font_set_mode(0);
        font_set_tint(0x808080);
    }
}
#endif
