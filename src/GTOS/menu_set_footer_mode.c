/* Menu: sets the running menu's byte at 0x102. */
#include "menu_context.h"

extern struct MenuContext *g_gtos_active_menu_ctx;

void menu_set_footer_mode(int mode)
{
    g_gtos_active_menu_ctx->footer_mode = mode;
}
