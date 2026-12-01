/* Loads entry 12 + language of messages.dat into g_gtmenu_eu_loc_str_buf. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_lang_unit_mode;
extern char g_gtmenu_eu_loc_str_buf[];
void *cd_open_archive_header();
void *cd_load_archive_entry();

void load_notices_dat(void)
{
    char *path;
    unsigned char lang;
    void *header;
    int buf[512];
    int lba;

    path = "messages.dat";
    lang = *(unsigned char *)&g_gtmenu_lang_unit_mode;
    header = cd_open_archive_header(path, &lba, buf, 0x800);
    cd_load_archive_entry(path, header, lba, lang + 12, g_gtmenu_eu_loc_str_buf, 0);
}
#endif
