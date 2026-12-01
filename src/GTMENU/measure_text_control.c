typedef struct {
    unsigned int width : 16;
    unsigned int height : 16;
} TextExtent;

extern unsigned short g_gtmenu_page_font_vmetrics[2];

TextExtent measure_text_control(TextExtent extent, unsigned char code)
{
    unsigned short *metrics;
    int first_metric;
    int line_height;

    metrics = g_gtmenu_page_font_vmetrics;
    first_metric = *metrics++;
    line_height = *metrics + first_metric;
    if ((code & 0x80) == 0) {
        switch (code & 0x7f) {
        case 0x0e:
            extent.width = 0;
            break;
        case 0x35:
            if (extent.width == 0) {
                extent.height = line_height + extent.height;
            } else {
                extent.width = 0;
            }
            break;
        }
    }
    return extent;
}
