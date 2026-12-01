/* Page image cache: the slot holding the image called name, its VRAM position stored through pos;
   -1 when no slot holds it. */
extern char g_gtmenu_page_img_cache_names[];
extern int g_gtmenu_page_img_cache_vram;
int strcmp();

static int cursor_history_find(int *pos, int name)
{
    int found;
    int slot;
    int offset;

    found = -1;
    slot = 0;
    /* kept: the plain form compiles differently; cause not established */
    for (;;) {
        if (slot < 32) {
            offset = slot * 68;
            if (strcmp(g_gtmenu_page_img_cache_names + offset, name) == 0) {
                found = slot;
                *pos = *(int *)((char *)&g_gtmenu_page_img_cache_vram + offset);
            }
            slot++;
            if (found < 0) {
                continue;
            }
        }
        break;
    }
    return found;
}
