/* The quick menu run before and after a race: sets up its state, runs the screen stack and returns the choice. */
#include <stdio.h>
#include "race_menu_root.h"
#include "quick_menu.h"

asm("\t.comm\tg_gtmain_quick_menu_state, 20\n");
extern unsigned char g_gtmain_course_ranking_idx;
extern char g_gtmain_menu_root_ctx[];
extern char g_gtmain_menu_root_screen_desc[];

void race_menu_set_initial_screen();
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector_west(void);
#else
void xa_init_stream_sector(void);
#endif
void xa_stop(int);
#ifdef VERSION_EU
int race_menu_run_loop_eu(void);
#else
int race_menu_run_loop(void);
#endif

int quick_menu_run(struct GTScreenDescriptor *screen, int can_replay, struct ScrollMenu *menu, char *actions, int kind)
{
    g_gtmain_quick_menu_state.menu = menu;
    g_gtmain_quick_menu_state.actions = actions;
    g_gtmain_quick_menu_state.can_replay = can_replay;
    g_gtmain_quick_menu_state.car_yaw = 0xe00;
    g_gtmain_quick_menu_state.show_car = 0;
    g_gtmain_quick_menu_state.kind = kind;
    g_gtmain_quick_menu_state.course = g_gtmain_course_ranking_idx;
    race_menu_set_initial_screen(screen);
    race_menu_set_root(g_gtmain_menu_root_ctx, (struct GTScreenDescriptor *)g_gtmain_menu_root_screen_desc);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
    xa_stop(1);
    printf("---- quick end ( ret = %d ) -----\n", g_gtmain_quick_menu_state.result);
    return g_gtmain_quick_menu_state.result;
}
