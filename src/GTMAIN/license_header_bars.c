extern short g_gtmain_license_hdr_bar_rect[4], g_gtmain_license_subhdr_rect[4], g_gtmain_license_footer_rect[4], g_gtmain_license_divider_line[4];
int draw_rect_poly();
void draw_line_f2();

int draw_license_header_bars(int ot)
{
    draw_line_f2(ot, (int)g_gtmain_license_divider_line, 0xff);
    draw_rect_poly(ot, (int)g_gtmain_license_hdr_bar_rect, 0xaa162c);
    draw_rect_poly(ot, (int)g_gtmain_license_subhdr_rect, 0);
    return draw_rect_poly(ot, (int)g_gtmain_license_footer_rect, 0);
}
