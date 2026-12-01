int menu_play_sfx_gtmain(int);

int menu_step_cursor(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap)
{
    if (buttons & dec_mask) {
        if (sound >= 0) {
            menu_play_sfx_gtmain(sound);
        }
        value--;
        if (value < 0) {
            if (wrap != 0) {
                value = count - 1;
            } else {
                value = 0;
            }
        }
    }
    if (buttons & inc_mask) {
        if (sound >= 0) {
            menu_play_sfx_gtmain(sound);
        }
        value++;
        if (value >= count) {
            if (wrap != 0) {
                value = 0;
            } else {
                value = count - 1;
            }
        }
    }
    return value;
}
