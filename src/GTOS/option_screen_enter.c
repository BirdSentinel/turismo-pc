/* Entering the option screen: points the options at their place in the save data, resets the page carousel and starts its music. */
#ifndef VERSION_US
#include <sys/types.h>
#include <stdio.h>
#include "options.h"
extern char g_gtos_opt_page_carousel_jp[];
extern int g_gtos_option_subpage_active;
extern char g_gtos_options_ptr[];
extern char g_gtos_save_game_ram[];
#ifdef VERSION_EU
struct OptionMenu {
    unsigned char count;
    signed char selected;
    signed char visible;
    signed char scroll;
    void *items;
    unsigned char flags;
    unsigned char item_height;
    unsigned char item_gap;
    unsigned char wrap_enabled;
    unsigned char previous_selected;
    unsigned char pad[3];
};
typedef struct {
    int item_type;
    char *title;
} MusicMenuItem;
extern MusicMenuItem g_gtos_opt_bgm_items_eu[];
extern struct OptionMenu g_gtos_opt_bgm_menu_eu;
int music_track_count(void);
int music_track_title_eu(int);
#endif
void shell_xa_play();
void menu_list_reset();

int option_screen_enter(void)
{
#ifdef VERSION_EU
    int count;
    int i;
    MusicMenuItem *items;

    count = music_track_count();
    g_gtos_opt_bgm_menu_eu.count = 10;
    if (count > 26) {
        count = 26;
    }
    items = g_gtos_opt_bgm_items_eu;
    for (i = 0; i < count; i++) {
        items[i].title = (char *)music_track_title_eu(i);
    }
    *(char *)&g_gtos_option_subpage_active = 0;
    *(struct Options **)g_gtos_options_ptr = (struct Options *)(g_gtos_save_game_ram + 27416);
    menu_list_reset(g_gtos_opt_page_carousel_jp);
    shell_xa_play(7);
    return 0;
#else
    short base;
    int view_volume;
    struct Options *options;

    /* kept: the plain form compiles differently; cause not established */
    base = (int)g_gtos_save_game_ram;
    view_volume = ((struct Options *)(g_gtos_save_game_ram + 27416))->view_volume;
    options = (struct Options *)(g_gtos_save_game_ram + 27416);
    printf("view volume %d\n", view_volume);
    *(char *)&g_gtos_option_subpage_active = 0;
    *(struct Options **)g_gtos_options_ptr = options;
    menu_list_reset(g_gtos_opt_page_carousel_jp);
    shell_xa_play(7);
    return 0;
#endif
}
#endif
