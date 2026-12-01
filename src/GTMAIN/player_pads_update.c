extern char g_gtmain_p1_pad_state[];
extern char g_gtmain_aux_pad_state[];
extern char g_gtmain_p2_pad_state[];
extern char g_gtmain_p1_controller_config[];
extern char g_gtmain_p2_controller_config[];
int pad_update(void);
void poll_player_pad(char *, char *);

void update_player_pads(void)
{
    pad_update();
    poll_player_pad(g_gtmain_p1_pad_state, g_gtmain_p1_controller_config);
    poll_player_pad(g_gtmain_p2_pad_state, g_gtmain_p2_controller_config);
    poll_player_pad(g_gtmain_aux_pad_state, g_gtmain_p1_controller_config);
}
