/* Name entry: draws the on-screen keyboard for the player's name. */
#ifdef VERSION_US
extern char g_gtmain_us_name_entry_kbd[16] ;
void keyboard_draw();
int name_entry_draw(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw(ot, (int)g_gtmain_us_name_entry_kbd, x + 0x20, y + 0x38, shade);
    return 0;
}
#endif
