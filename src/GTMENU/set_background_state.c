/* Sets the background drawer's state byte and clears its flag. */
extern struct {
    char state;
    char flag;
} g_gtmenu_bg_fade_state;

void set_background_state(char state)
{
    g_gtmenu_bg_fade_state.flag = 0;
    g_gtmenu_bg_fade_state.state = state;
}
