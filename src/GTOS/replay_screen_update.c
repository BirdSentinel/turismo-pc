/* Replay screen: update handler for its menu (load, edit title, delete, demonstration, exit). */
#include "scroll_menu.h"
extern signed char *g_gtos_active_menu_ctx;
extern struct ScrollMenu replay_menu;
extern char g_gtos_mc_screen_desc[];
extern void *k_gtos_demo_replay_screen_desc[];
extern char g_gtos_exit_screen[];
int draw_menu_background();
void shell_xa_poll(void);
void kanji_cache_enable(void);
int scroll_menu_poll(struct ScrollMenu *, signed char *);
void menu_play_sfx(int);
void mc_setup_replay_load(void (*)(void), void (*)(int, int, int, int));
void mc_setup_replay_save(int, int, int, int, int, int, int, int, void (*)(void), void (*)(int, int, int, int));
void menu_push_screen(char *);

enum ReplayMenuItem {
    REPLAY_MENU_LOAD,
    REPLAY_MENU_EDIT_TITLE,
    REPLAY_MENU_DELETE,
    REPLAY_MENU_DEMONSTRATION,
    REPLAY_MENU_EXIT
};

static void replay_mc_bg_draw(int screen, int x, int y, int brightness)
{
    int half = brightness >> 1;
    draw_menu_background(screen + 8000, x, y, half, half, half);
    shell_xa_poll();
}

int replay_screen_update(void)
{
    signed char *input = g_gtos_active_menu_ctx;
    int result = 0;

    shell_xa_poll();
    if (*input != 0) {
        kanji_cache_enable();
        switch (scroll_menu_poll(&replay_menu, input + 2)) {
        case SCROLL_MENU_CANCEL:
        case REPLAY_MENU_EXIT:
            menu_play_sfx(2);
            result = 1;
            break;
        case REPLAY_MENU_LOAD:
            menu_play_sfx(4);
            mc_setup_replay_load(shell_xa_poll, replay_mc_bg_draw);
            menu_push_screen(g_gtos_mc_screen_desc);
            result = 3;
            break;
        case REPLAY_MENU_EDIT_TITLE:
            menu_play_sfx(4);
            mc_setup_replay_save(0, 2, 0, 0, 0, 0, 0, 0, shell_xa_poll, replay_mc_bg_draw);
            menu_push_screen(g_gtos_mc_screen_desc);
            result = 3;
            break;
        case REPLAY_MENU_DELETE:
            menu_play_sfx(4);
            mc_setup_replay_save(0, 1, 0, 0, 0, 0, 0, 0, shell_xa_poll, replay_mc_bg_draw);
            menu_push_screen(g_gtos_mc_screen_desc);
            result = 3;
            break;
        case REPLAY_MENU_DEMONSTRATION:
            menu_play_sfx(4);
            mc_setup_replay_load(shell_xa_poll, replay_mc_bg_draw);
            menu_push_screen((char *)k_gtos_demo_replay_screen_desc);
            result = 3;
            break;
        case SCROLL_MENU_NONE:
            break;
        default:
            menu_play_sfx(4);
            menu_push_screen(g_gtos_exit_screen);
            result = 3;
            break;
        }
    }
    return result;
}
