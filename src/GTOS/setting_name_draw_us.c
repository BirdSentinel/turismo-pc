/* Setting name entry (North America): the on-screen keyboard's edit state and its draw routine. */
#ifdef VERSION_US
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
void keyboard_draw_us();
void setting_name_draw_us(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw_us(ot, setting_name_keyboard, x + 32, y + 48, shade);
}
#endif
