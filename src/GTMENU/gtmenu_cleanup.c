void bgm_stop();
void page_invalidate_hit_rects();
int page_widgets_free();
void page_layout_free();

void gtmenu_cleanup(void)
{
    page_layout_free();
    page_invalidate_hit_rects();
    page_widgets_free();
    bgm_stop();
}
