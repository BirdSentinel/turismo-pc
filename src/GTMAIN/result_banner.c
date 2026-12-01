#ifndef VERSION_EU
/* Result screen banner: a caption on a shaded band across the top of the screen. */
short k_gtmain_result_banner_top_rect[4] = { 0, 0, 320, 24 };
/* x0, y0, x1, y1 as shorts: 0, 24, 320, 48 */
char k_gtmain_result_banner_sub_rect[8] = {
    0x00, 0x00, 0x18, 0x00, 0x40, 0x01, 0x30, 0x00,
};
void draw_caption();
int draw_rect_poly();

void draw_result_banner(int ot, int caption, int shade)
{
    draw_caption(ot, 0xc, 0x808080, caption);
    draw_rect_poly(ot, (int)k_gtmain_result_banner_top_rect, shade);
    draw_rect_poly(ot, (int)k_gtmain_result_banner_sub_rect, 0);
}
#endif
