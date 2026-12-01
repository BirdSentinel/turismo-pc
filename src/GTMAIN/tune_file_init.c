/* Tune file menu init: the last row reads Return, or Start with the cursor on it in mode 2. */
#include <sys/types.h>
#include <stdio.h>
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092938[];
extern char g_jp_str_80092DC8[];
#endif
extern int g_gtmain_tune_file_return_label_ptr;
extern char g_gtmain_tune_file_scroll_menu[];
extern int g_gtmain_tune_file_menu_cursor;
extern int g_gtmain_tune_mc_reload_pending;
extern int g_gtmain_pit_menu_status;
void menu_bgm_play();
void scroll_menu_reset_gtmain();
int scroll_menu_sync_previous_gtmain();
void tune_car_info_init();
void set_part_masks();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_menu_start[];
#endif

int tune_file_init(void)
{
    int menu;
    int mode;

    *(char *)&g_gtmain_tune_mc_reload_pending = 0;
    tune_car_info_init();
    menu = (int)(char *)&g_gtmain_tune_file_scroll_menu;
    scroll_menu_reset_gtmain(menu);
    mode = *(char *)&g_gtmain_pit_menu_status;
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_tune_file_return_label_ptr = (int)(g_gtmain_str_menu_start + 1540);
#else
    g_gtmain_tune_file_return_label_ptr = (int)g_jp_str_80092DC8;
#endif
    if (mode == 2) {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_tune_file_return_label_ptr = (int)g_gtmain_str_menu_start;
#else
        g_gtmain_tune_file_return_label_ptr = (int)g_jp_str_80092938;
#endif
        *(char *)&g_gtmain_tune_file_menu_cursor = 4;
        scroll_menu_sync_previous_gtmain(menu);
        menu_bgm_play(0x10);
        set_part_masks();
    }
    printf((int)"setting page.\n");
    return 0;
}
