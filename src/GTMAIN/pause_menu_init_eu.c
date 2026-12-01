#include "pause_menu.h"
#ifdef VERSION_EU
extern signed char g_gtmain_eu_pad1_unplug_frames, g_gtmain_eu_pad2_unplug_frames;
extern char g_gtmain_eu_pause_selected_idx, g_gtmain_eu_pause_item_count, g_gtmain_eu_pause_active;
extern unsigned char *g_gtmain_eu_pause_active_list;
extern char *g_gtmain_eu_pause_label_table[];
extern int crt_strlen(char *text);

extern struct MenuBox g_gtmain_eu_pause_menu_box;

void init_pause_menu(void)
{
    unsigned char *table = g_gtmain_eu_pause_active_list;
    int item;
    int max = 0;
    int count;
    int len;

    g_gtmain_eu_pause_active = 0;
    g_gtmain_eu_pad1_unplug_frames = 0;
    g_gtmain_eu_pad2_unplug_frames = 0;
    g_gtmain_eu_pause_selected_idx = 0;
    count = 0;
    item = table[0];
    while (item != 0) {
        len = crt_strlen(g_gtmain_eu_pause_label_table[item]);
        if (max < len) {
            max = len - 1;
        }
        count++;
        item = g_gtmain_eu_pause_active_list[count];
    }
    g_gtmain_eu_pause_menu_box.w = max * 9 + 4;
    g_gtmain_eu_pause_menu_box.h = count * 10 + 4;
    g_gtmain_eu_pause_menu_box.x = (320 - g_gtmain_eu_pause_menu_box.w) >> 1;
    g_gtmain_eu_pause_item_count = count;
    g_gtmain_eu_pause_menu_box.y = (240 - g_gtmain_eu_pause_menu_box.h) >> 1;
}
#endif
