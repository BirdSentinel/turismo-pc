/* Title menu cursor blink: the item under the cursor shows for part of each
   12-frame cycle, the other items always. */
extern int g_gtos_title_cursor_blink_frame;
extern int g_gtos_title_cursor_index;
void title_show_items(int);

void title_blink_cursor(void)
{
    int on = g_gtos_title_cursor_blink_frame >= 5;
    int cursor = g_gtos_title_cursor_index;
    title_show_items((on << cursor) | ~(1 << cursor));
}
