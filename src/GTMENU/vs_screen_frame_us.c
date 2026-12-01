#ifdef VERSION_US
extern int g_gtmenu_us_vs_screen_state;
void vs_screen_draw();
void vs_screen_update();
void vs_screen_handle_pad();

void vs_screen_event_us(int event)
{
    vs_screen_handle_pad(g_gtmenu_us_vs_screen_state, event);
    vs_screen_update(g_gtmenu_us_vs_screen_state);
    vs_screen_draw(g_gtmenu_us_vs_screen_state, event);
}
#endif
