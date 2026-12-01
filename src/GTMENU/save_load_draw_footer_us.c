/* Save/load screen: the memory-card "checking" line in its footer box, over darkened choices. */
#ifdef VERSION_US
#include "menu_box.h"

extern char g_gtmenu_us_loc_mc_checking_str[];
void draw_text_in_box(int ot, struct MenuBox *box, int color, char *text);
int save_load_darken_choices(int);

int save_load_draw_checking_us(int ot)
{
    struct MenuBox box;

    box.top = 350;
    box.right = 640;
    box.left = 0;
    box.bottom = 356;
    draw_text_in_box(ot, &box, 0x707070, g_gtmenu_us_loc_mc_checking_str);
    return save_load_darken_choices(ot);
}
#endif
