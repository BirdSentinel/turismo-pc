extern int g_gtmenu_nav_rects_built;

void page_invalidate_hit_rects(void)
{
    g_gtmenu_nav_rects_built = 0;
}
