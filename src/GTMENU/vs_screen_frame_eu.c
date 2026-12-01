#ifdef VERSION_EU
extern int g_gtmenu_eu_vs_screen_state;
void vs_screen_draw();
void vs_screen_update();
void vs_screen_handle_pad();

void vs_screen_frame_eu(int event)
{
    vs_screen_handle_pad(g_gtmenu_eu_vs_screen_state, event);
    vs_screen_update(g_gtmenu_eu_vs_screen_state);
    vs_screen_draw(g_gtmenu_eu_vs_screen_state, event);
}
#endif
