extern char g_gtmain_track_banner_labels[];
#if defined(VERSION_US) || defined(VERSION_EU)
char g_gtmain_race_caption_labels[16] = {
    0x00, 0x00, 0x00, 0x00, 0x90, 0xc4, 0x08, 0x80, 0x00, 0x00, 0x00, 0x00, 0x88, 0xc4, 0x08, 0x80,
};
#else
extern char g_gtmain_race_caption_labels[16];
#endif
void center_text_entries();

void center_race_labels(void)
{
    center_text_entries(2, (int)g_gtmain_track_banner_labels);
    center_text_entries(3, (int)g_gtmain_race_caption_labels);
}
