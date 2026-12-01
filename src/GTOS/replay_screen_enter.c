/* Replay screen: its menu, its screen table and its enter handler. */
#include "scroll_menu.h"
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_replay_menu_items_west[];
extern char g_gtos_loc_strings_buf[];
int replay_screen_update(void);
int replay_screen_draw();
int replay_screen_enter(void);
void menu_screen_noop(void);
struct ScrollMenu replay_menu = { 5, 0, 5, 8, (struct ScrollMenuItem *)g_gtos_replay_menu_items_west, 1, 14, 5, 1 };
void *g_gtos_replay_theater_screen[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1bad, (void *)replay_screen_update, (void *)replay_screen_draw,
    (void *)replay_screen_enter, (void *)menu_screen_noop, (void *)0xf,
};
#else
extern char g_gtos_replay_menu_items_jp[];
extern char g_gtos_strings_jp[];
int replay_screen_update(void);
int replay_screen_draw();
int replay_screen_enter(void);
void menu_screen_noop(void);
struct ScrollMenu replay_menu = { 5, 0, 5, 8, (struct ScrollMenuItem *)g_gtos_replay_menu_items_jp, 1, 14, 5, 1 };
void *g_gtos_replay_theater_screen[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x13f8, (void *)replay_screen_update, (void *)replay_screen_draw,
    (void *)replay_screen_enter, (void *)menu_screen_noop, (void *)0xf,
};
#endif
void shell_xa_play(int);
void scroll_menu_reset_gtos(struct ScrollMenu *);

int replay_screen_enter(void)
{
    scroll_menu_reset_gtos(&replay_menu);
#if defined(VERSION_US) || defined(VERSION_EU)
    shell_xa_play(6);
#else
    shell_xa_play(5);
#endif
    return 0;
}
