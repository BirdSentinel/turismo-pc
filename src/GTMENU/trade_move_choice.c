extern short g_gtmenu_trade_selected_opt;
extern char g_gtmenu_trade_pulse_phase;
void menu_play_sfx_gtmenu(int);

void trade_move_choice(int delta)
{
    int v = g_gtmenu_trade_selected_opt + delta;

    if ((unsigned int)v >= 2) {
        menu_play_sfx_gtmenu(6);
    } else {
        menu_play_sfx_gtmenu(0);
        g_gtmenu_trade_selected_opt = v;
        g_gtmenu_trade_pulse_phase = 100;
    }
}
