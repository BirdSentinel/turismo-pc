extern void *g_gtmain_ot_cur_prio2_hud;
extern short g_gtmain_footer_choice_index;
#if defined(VERSION_US) || defined(VERSION_EU)
extern const char k_gtmain_hud_at_label[];
extern const char k_gtmain_hud_mt_label[];
#else
const char k_gtmain_hud_at_label[4] = "AT";
const char k_gtmain_hud_mt_label[4] = "MT";
#endif
extern short k_gtmain_transmission_left_rect[4];
extern short k_gtmain_transmission_right_rect[4];
int choice_box_blink_color(int);
void draw_choice_box(unsigned int *, unsigned int, const char *, short *, int);

void draw_transmission_choice_boxes(void)
{
    void *ot = g_gtmain_ot_cur_prio2_hud;
    int a1 = choice_box_blink_color(0);
    int s0 = 0;
    if (g_gtmain_footer_choice_index != 0) {
        int swap_color = a1;
        a1 = s0;
        s0 = swap_color;
    }
    draw_choice_box(ot, a1, k_gtmain_hud_at_label, k_gtmain_transmission_left_rect, 64);
    draw_choice_box(ot, s0, k_gtmain_hud_mt_label, k_gtmain_transmission_right_rect, 160);
}
