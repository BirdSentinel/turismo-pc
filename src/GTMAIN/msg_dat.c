extern char g_gtmain_loc_string_block[];
extern char g_gtmain_eu_hud_locale_text_bank[];
extern int g_gtmain_eu_language_index;
extern int g_gtmain_eu_session_settings;
extern char g_gtmain_eu_license_desc_table[];
int archive_read_header();
int archive_load_entry();

void load_msg_dat(void)
{
    int name;
    unsigned int entry;
    int header;
    int header_buf[512];
    int base_sector;

    name = (int)"messages.dat";
    entry = *(unsigned char *)&g_gtmain_eu_language_index;
    header = archive_read_header(name, (int)&base_sector, (int)&header_buf, 0x800);
    archive_load_entry(name, header, base_sector, entry, (int)g_gtmain_eu_hud_locale_text_bank, 0);
    archive_load_entry(name, header, base_sector, entry + 6, (int)g_gtmain_loc_string_block, 0);
    if (*(unsigned short *)&g_gtmain_eu_session_settings == 0x402) {
        archive_load_entry(name, header, base_sector, entry + 0x12, (int)g_gtmain_eu_license_desc_table, 0);
    }
}
