#include <sys/types.h>
#include <stdio.h>
extern char g_gtmain_default_race_params[];
extern char g_gtmain_event_race_params_tbl[];
extern char g_gtmain_catchup_boost_cfg[];
extern int g_gtmain_race_assist_option;
extern char g_gtmain_ai_steer_gain_index[];
extern char g_gtmain_event_setup_backup[];
extern int g_gtmain_driving_option_flag;
extern char g_gtmain_session_settings[];
int current_race_param_index();
void set_tire_temperature_level();
void set_catchup_boost_level();
int crt_memcpy();

struct RaceParameters {
    unsigned char bytes[32];
};

struct RaceSettings {
    unsigned char unused0;
    unsigned char mode;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned char unused2[1040];
#else
    unsigned char unused2[1036];
#endif
    unsigned char option;
    unsigned char choice;
    unsigned char after_choice_padding[6];
    unsigned char value;
};

int current_race_param_index(void);
void set_tire_temperature_level(int);
void set_catchup_boost_level(int);
void hex_dump(unsigned char *, unsigned int);

void load_race_params(void)
{
    int index;
    struct RaceSettings *settings;
    char *options;
    int option;

    crt_memcpy(g_gtmain_catchup_boost_cfg, g_gtmain_event_setup_backup, 69);
    crt_memcpy(g_gtmain_ai_steer_gain_index + 17, g_gtmain_default_race_params, 32);
    index = current_race_param_index();
    if (index >= 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_memcpy(g_gtmain_ai_steer_gain_index + 17, &((struct RaceParameters *)g_gtmain_event_race_params_tbl)[index], 32);
#else
        struct RaceParameters *parameters = &((struct RaceParameters *)g_gtmain_event_race_params_tbl)[index];
        crt_memcpy(g_gtmain_ai_steer_gain_index + 17, parameters, 32);
        printf("Race Paramater Number = %d %08X\n", index, parameters);
        hex_dump(g_gtmain_ai_steer_gain_index + 17, 32);
#endif
        settings = (struct RaceSettings *)g_gtmain_session_settings;
    } else {
        settings = (struct RaceSettings *)g_gtmain_session_settings;
    }
    if ((unsigned char)g_gtmain_session_settings[1] == 2) {
        unsigned char configOption = settings->option;
        int configValue = settings->value;
        *(unsigned char *)&g_gtmain_race_assist_option = configOption;
        set_tire_temperature_level(configValue);
        set_catchup_boost_level(settings->choice);
    }
    option = *(unsigned char *)&g_gtmain_driving_option_flag + 1;
    if (option >= 2) {
        option = 0;
        options = g_gtmain_ai_steer_gain_index;
    } else {
        options = g_gtmain_ai_steer_gain_index;
    }
    options[0] = option;
    options[11] = option;
}
