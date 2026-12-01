/* Page image cache: record an image's name and VRAM position (x | y << 16) in a slot of the
   32-slot table; a slot is 68 bytes, the name's 64 then the position at the vram label. */
extern char g_gtmenu_page_img_cache_names[];
extern int g_gtmenu_page_img_cache_vram;
int crt_strcpy();

void cursor_history_set(int slot, int name, int x, int y)
{
    int offset;

    offset = slot * 68;
    crt_strcpy(offset + (int)g_gtmenu_page_img_cache_names, name);
    *(int *)((int)&g_gtmenu_page_img_cache_vram + offset) = x | y << 16;
}
