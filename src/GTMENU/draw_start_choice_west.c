#if defined(VERSION_US) || defined(VERSION_EU)
typedef struct {
    short left, top, right, bottom;
} MenuBounds;

struct MenuObj {
    short entries[10];
    short selected;
    unsigned char before_state_padding[6];
    short state[16];
    unsigned char pad3C[22136];
    short frame;
};

extern MenuBounds k_gtmenu_vs_start_btn_box[];
extern MenuBounds k_gtmenu_vs_cancel_btn_box[];
extern char g_gtmenu_loc_mc_swap_retry_prompt[];
void draw_choice_pair();

void draw_start_choice(struct MenuObj *menu, int row, int draw)
{
    if (row == 0) {
        draw_choice_pair(menu, menu->entries[1], draw, k_gtmenu_vs_start_btn_box, k_gtmenu_vs_cancel_btn_box,
                      g_gtmenu_loc_mc_swap_retry_prompt + 91, g_gtmenu_loc_mc_swap_retry_prompt + 83, menu->frame);
    }
}
#endif
