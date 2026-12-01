/* Results: the European header banner, a caption over a bar in the caller's colour and a strip in colour 0. */
#ifdef VERSION_EU
short g_gtmain_eu_result_hdr_bar_rect[4] = { 0, 0, 320, 16 };
short g_gtmain_eu_result_subhdr_rect[4] = { 0, 16, 320, 40 };
void draw_caption();
int draw_rect_poly();

void draw_result_banner_eu(int ot, int caption, int bar_color)
{
    draw_caption(ot, 4, 0x808080, caption);
    draw_rect_poly(ot, g_gtmain_eu_result_hdr_bar_rect, bar_color);
    draw_rect_poly(ot, g_gtmain_eu_result_subhdr_rect, 0);
}
#endif
