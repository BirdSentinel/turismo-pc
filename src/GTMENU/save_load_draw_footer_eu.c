/* Save/load screen: the memory-card "checking" line in its footer box, over darkened choices. */
#ifdef VERSION_EU
#include "menu_box.h"

extern char g_gtmenu_eu_loc_mc_checking_str[];
void draw_text_in_box(int ot, struct MenuBox *box, int color, char *text);
int save_load_darken_choices(int);

int save_load_draw_checking_eu(int ot)
{
    struct MenuBox box;

    box.top = 366;
    box.right = 640;
    box.left = 0;
    box.bottom = 372;
    draw_text_in_box(ot, &box, 0x707070, g_gtmenu_eu_loc_mc_checking_str);
    return save_load_darken_choices(ot);
}
#endif
