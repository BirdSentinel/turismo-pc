struct GtmenuPlayerSaveState {
    char pad[27624];
    int flags;
};
extern struct GtmenuPlayerSaveState g_gtmenu_gtos_player_state;
void gtmenu_cleanup();
void gtmenu_spu_state_save();
void gtmenu_hw_shutdown();
void handoff_state_and_reboot();

static void gtmenu_exit_save_state(void)
{
    gtmenu_cleanup();
    g_gtmenu_gtos_player_state.flags |= 0x10c40037;
    gtmenu_spu_state_save(&g_gtmenu_gtos_player_state);
    gtmenu_hw_shutdown();
    handoff_state_and_reboot(&g_gtmenu_gtos_player_state);
}
