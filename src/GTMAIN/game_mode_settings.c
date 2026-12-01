/* Applies the game mode's race rules: catch-up boost and the tire temperature level. */
#if defined(VERSION_US)
#define g_gtmain_session_settings g_gtmain_us_session_settings
#elif defined(VERSION_EU)
#define g_gtmain_session_settings g_gtmain_eu_session_settings
#endif

extern unsigned char g_gtmain_session_settings[];
void catchup_params_init(int);
void set_tire_temperature_level(int);
void physics_init_tables();
void set_catchup_base_scale(int);

void apply_game_mode_settings(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int volume = 100;
    if (g_gtmain_session_settings[0] == 1) {
        volume = 125;
    }
    set_catchup_base_scale(volume);
#endif
    switch (g_gtmain_session_settings[1]) {
    case 4:
        catchup_params_init(0);
        set_tire_temperature_level(0);
        break;
    case 0:
        catchup_params_init(1);
        set_tire_temperature_level(0);
        break;
    case 1:
        catchup_params_init(0);
        break;
    case 2:
    case 3:
    case 5:
        catchup_params_init(1);
        break;
    }
    physics_init_tables(1);
}
