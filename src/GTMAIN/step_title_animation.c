extern short g_gtmain_title_anim_countdown;
extern unsigned char g_gtmain_title_anim_blink_parity;

void step_title_animation(void)
{
    short v = g_gtmain_title_anim_countdown;
    if (v > 0) {
        g_gtmain_title_anim_countdown = v - 1;
    }
    g_gtmain_title_anim_blink_parity = (g_gtmain_title_anim_blink_parity + 1) & 1;
}
