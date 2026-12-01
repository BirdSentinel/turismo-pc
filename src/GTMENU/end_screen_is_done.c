extern int g_gtmenu_end_screen_ticks;

int end_screen_is_done(void)
{
    return (unsigned char)(g_gtmenu_end_screen_ticks < 0x1f4) ^ 1;
}
