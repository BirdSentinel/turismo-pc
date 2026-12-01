extern char g_gtmain_catchup_boost_cfg[];
extern char g_gtmain_event_setup_backup[];
int crt_memcpy();

void save_default_race_params(void)
{
    crt_memcpy((int)g_gtmain_event_setup_backup, (int)g_gtmain_catchup_boost_cfg, 0x45);
}
