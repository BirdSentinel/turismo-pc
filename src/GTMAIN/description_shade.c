#if defined(VERSION_US) || defined(VERSION_EU)
extern short description_panel_rect[4];
#else
short description_panel_rect[4] = { 8, 56, 312, 198 };
#endif
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
void *add_tpage_prim(unsigned int *, unsigned short);

void shade_description_panel(int ot)
{
    draw_rect_poly((unsigned int *)ot, (unsigned int *)description_panel_rect, 0x2000000);
    add_tpage_prim((unsigned int *)ot, 0x200);
}
