/* License name entry: draws the on-screen keyboard for the licence holder's name. */
extern char g_gtmain_license_name_kbd_state[16];
void keyboard_draw();

int license_name_entry_draw(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw(ot, (int)g_gtmain_license_name_kbd_state, x + 0x20, y + 0x38, shade);
    return 0;
}
