/* Catch-up boost presets: the boost percentage and the gaps at which it starts and peaks. */
extern unsigned char g_gtmain_catchup_boost_cfg[3];

void set_catchup_boost_level(int level)
{
    switch (level) {
    case 1:
        g_gtmain_catchup_boost_cfg[0] = 15;
        g_gtmain_catchup_boost_cfg[1] = 20;
        g_gtmain_catchup_boost_cfg[2] = 100;
        break;
    case 2:
        g_gtmain_catchup_boost_cfg[0] = 20;
        g_gtmain_catchup_boost_cfg[1] = 10;
        g_gtmain_catchup_boost_cfg[2] = 20;
        break;
    default:
        g_gtmain_catchup_boost_cfg[0] = 0;
        g_gtmain_catchup_boost_cfg[1] = 0;
        g_gtmain_catchup_boost_cfg[2] = 0;
        break;
    }
}
