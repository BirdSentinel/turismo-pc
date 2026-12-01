extern signed char g_gtmain_license_desc_scroll_row;
extern signed char g_gtmain_license_desc_scroll_subpx;
extern int g_gtmain_back_buffer_idx;

void *gtmain_add_draw_area(unsigned int *, unsigned int, unsigned int, unsigned int);
#if defined(VERSION_US) || defined(VERSION_EU)
int font_set_face(int);
void font_set_tint(unsigned int);
int draw_description_text();
#else
void draw_text_line(int, int, int, unsigned char *);
#endif

void draw_description_panel(int ot, int text)
{
    int y;
    int offset;
#if defined(VERSION_US) || defined(VERSION_EU)
    int packed;

    y = 64;
    if (g_gtmain_license_desc_scroll_row != 0)
        y -= g_gtmain_license_desc_scroll_row * 12;
    y -= g_gtmain_license_desc_scroll_subpx;
    offset = -(g_gtmain_back_buffer_idx != 0) & 0xf0;
    packed = offset << 11;
    gtmain_add_draw_area((unsigned int *)ot, packed, offset << 10, ((offset + 239) << 10) | 319);
    font_set_face(1);
    font_set_tint(0x808080);
    draw_description_text(text, 1, y, ot);
    gtmain_add_draw_area((unsigned int *)ot, packed, ((offset + 64) << 10) | 8, ((offset + 195) << 10) | 311);
#else
    int x;
    int count;
    unsigned char *line;
    unsigned char **lines = (unsigned char **)text;

    y = 64;
    offset = -(g_gtmain_back_buffer_idx != 0) & 0xf0;
    gtmain_add_draw_area((unsigned int *)ot, offset << 11, offset << 10, ((offset + 239) << 10) | 319);
    count = g_gtmain_license_desc_scroll_row;
    x = 22;
    if (count != 0) {
        --count;
        y = 46;
        while (count != 0) {
            --count;
            ++lines;
        }
    }
    count = g_gtmain_license_desc_scroll_subpx ? 9 : 8;
    y -= g_gtmain_license_desc_scroll_subpx;
    while (count != 0) {
        line = *lines++;
        if (!line)
            break;
        draw_text_line(ot, x, y, line);
        --count;
        y += 18;
    }
    gtmain_add_draw_area((unsigned int *)ot, offset << 11, ((offset + 64) << 10) | 8, ((offset + 189) << 10) | 311);
#endif
}
