extern int g_gtmenu_cursor_history_idx;
extern char g_gtmenu_page_img_cache_names[];
int crt_memcpy();

void cursor_history_clear(void)
{
    *(char *)&g_gtmenu_cursor_history_idx = 0;
    crt_memcpy((int)g_gtmenu_page_img_cache_names, 0, 0x880);
}
