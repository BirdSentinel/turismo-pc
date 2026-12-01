/* Arcade difficulty screen: a chosen level opens the maker select screen, cancel backs out. */
#include "menu_context.h"
#include "scroll_menu.h"

extern char *g_gtos_active_menu_ctx;
extern char g_gtos_arcade_difficulty_menu[];
extern char g_gtos_maker_select_screen[];
extern signed char g_gtos_menu_cmd_selection;
void arcade_xa_poll(void);
int scroll_menu_poll();
void menu_play_sfx(int);
int menu_push_screen();

int arcade_level_update(void)
{
    struct MenuContext *ctx = (struct MenuContext *)g_gtos_active_menu_ctx;
    int r = 0;
    arcade_xa_poll();
    if (ctx->active[0] != 0) {
        int choice = scroll_menu_poll(g_gtos_arcade_difficulty_menu, &ctx->pad[0]);
        if (choice == SCROLL_MENU_CANCEL) {
            menu_play_sfx(2);
            r = 1;
        } else if (choice != SCROLL_MENU_NONE) {
            menu_play_sfx(4);
            g_gtos_menu_cmd_selection = choice;
            menu_push_screen(g_gtos_maker_select_screen);
            r = 3;
        }
    }
    return r;
}
