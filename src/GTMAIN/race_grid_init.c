/* Race grid screen: menu set up on entry. */
#include "menu.h"
#include "menu_scroll.h"

int race_grid_init(void)
{
    int menu;

    /* kept: the plain form compiles differently */
    __asm__("lui %0, %%hi(g_gtmain_race_grid_menu_screen)" : "=r"(menu));
    __asm__("addiu %0, %0, %%lo(g_gtmain_race_grid_menu_screen)" : "=r"(menu) : "0"(menu));
    scroll_menu_reset_gtmain((struct ScrollMenu *)menu);
    return 0;
}
