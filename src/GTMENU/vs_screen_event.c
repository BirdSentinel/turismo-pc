extern int g_gtmenu_vs_state_ptr;
void vs_screen_draw();
void vs_screen_update();
void vs_screen_handle_pad();

void vs_screen_event(int event)
{
    vs_screen_handle_pad(g_gtmenu_vs_state_ptr, event);
    vs_screen_update(g_gtmenu_vs_state_ptr);
    vs_screen_draw(g_gtmenu_vs_state_ptr, event);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tvs_screen_frame_eu\nvs_screen_frame_eu = vs_screen_event\n");
#endif
