/* Fill colour of the selected choice box: red and green rise and fall over 16 frames. */
extern short g_gtmain_footer_choice_blink;

int choice_box_blink_color(int code)
{
    int blink = g_gtmain_footer_choice_blink;
    int level = blink & 7;
    if (blink & 8) {
        level ^= 7;
    }
    level <<= 5;
    return (code << 24) | ((level & 0xff) | ((level & 0xff) << 8));
}
