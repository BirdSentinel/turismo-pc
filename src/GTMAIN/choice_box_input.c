/* Two-box choice at the foot of the race screens (replay or next, AT or MT): selection, input, backdrop. */
short g_gtmain_footer_choice_index = 0;
short g_gtmain_footer_choice_blink = 0;
short k_gtmain_footer_choice_left_rect[4] = { 64, 209, 160, 225 };
short k_gtmain_footer_choice_right_rect[4] = { 160, 209, 256, 225 };
#if defined(VERSION_US) || defined(VERSION_EU)
short k_gtmain_footer_backdrop_rect[12] = { 0, 216, 320, 240, 64, 184, 160, 200, 160, 184, 256, 200 };
#else
short k_gtmain_footer_backdrop_rect[4] = { 0, 216, 320, 240 };
short k_gtmain_transmission_left_rect[4] = { 64, 184, 160, 200 };
short k_gtmain_transmission_right_rect[4] = { 160, 184, 256, 200 };
#endif
int draw_rect_poly();

void draw_choice_footer_bar(int ot)
{
    draw_rect_poly(ot, (int)k_gtmain_footer_backdrop_rect, 0);
}

void choice_box_reset(void)
{
    g_gtmain_footer_choice_blink = 0;
    g_gtmain_footer_choice_index = 0;
}

extern int g_gtmain_p1_pad_pressed;

void play_race_sfx();

int choice_box_update_input(void)
{
    unsigned short blink = g_gtmain_footer_choice_blink;
    int selection = g_gtmain_footer_choice_index;
    unsigned short buttons = *(unsigned short *)&g_gtmain_p1_pad_pressed;
    ++blink;
    g_gtmain_footer_choice_blink = blink;
    if (buttons & 0x80) {
        play_race_sfx(0);
        g_gtmain_footer_choice_blink = 0;
        if (--selection == -1)
            selection = 1;
    }
    if (buttons & 0x20) {
        play_race_sfx(0);
        g_gtmain_footer_choice_blink = 0;
        if (++selection >= 2)
            selection = 0;
    }
    g_gtmain_footer_choice_index = selection;
    if (buttons & 0x6000)
        return (short)selection;
    if (buttons & 0x9000)
        return -1;
    return -2;
}

int choice_box_confirm_pressed(void)
{
    return (unsigned char)((*(unsigned short *)&g_gtmain_p1_pad_pressed & 0x6000) != 0);
}

extern unsigned char g_gtmain_car0_trans_mode;

void choice_box_init_transmission(void)
{
    g_gtmain_footer_choice_index = g_gtmain_car0_trans_mode != 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl k_gtmain_transmission_left_rect\nk_gtmain_transmission_left_rect = k_gtmain_footer_backdrop_rect + 8\n"
    "\t.globl k_gtmain_transmission_right_rect\nk_gtmain_transmission_right_rect = k_gtmain_footer_backdrop_rect + 16\n");
#endif
