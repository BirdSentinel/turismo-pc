extern char g_gtmain_race_caption_labels[16];
extern const char g_gtmain_decimal_format[4];
static int start_countdown_colours[] = {0x80, 0x8080};
static int start_countdown_blink = 0;
extern short start_countdown_frames;
extern short start_countdown_seconds;
int font_printf();
int font_set_face();
int font_set_tint();
int font_print_string();

void draw_start_countdown(int ot, int y)
{
    int frames;
    int seconds;
    int blink;
    int colour;

    frames = start_countdown_frames;
    seconds = start_countdown_seconds;
    if (frames != 0 && seconds < 4) {
        font_set_face(3);
        blink = start_countdown_blink;
        start_countdown_blink = blink + 1;
        colour = start_countdown_colours[blink & 1];
        font_set_tint(colour);
        if (seconds != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
            font_printf(ot, 0x97, y, (int)"%d", seconds);
#else
            font_printf(ot, 0x97, y, (int)g_gtmain_decimal_format, seconds);
#endif
        } else {
            font_print_string(ot, *(short *)g_gtmain_race_caption_labels, y, *(char **)(g_gtmain_race_caption_labels + 4));
        }
    }
}
