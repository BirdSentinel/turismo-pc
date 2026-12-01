#if defined(VERSION_US) || defined(VERSION_EU)
#define WESTERN_OPTIONS
#endif

struct OptionInput {
    unsigned short unused0[2];
    unsigned short pressed;
    unsigned short unused6;
    unsigned short repeated;
};

#include "options.h"

extern char g_gtos_options_ptr[];

extern signed char g_gtos_opt_cfg1_cursor;
#ifdef WESTERN_OPTIONS
unsigned short g_gtos_opt_cfg1_value_limits[6] = { 0x000a, 0x0003, 0x0003, 0x0100, 0x0100, 0x0002 };
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
struct {
    int type;
    char *label;
} g_gtos_opt_cfg1_items[6] = {
    { 1, g_gtos_loc_strings_buf + 0x1e25 },
    { 1, g_gtos_loc_strings_buf + 0x1e15 },
    { 1, g_gtos_loc_strings_buf + 0x1e2d },
    { 5, g_gtos_loc_strings_buf + 0x1e4d },
    { 1, g_gtos_loc_strings_buf + 0x1e55 },
    { 5, g_gtos_loc_strings_buf + 0x1e6d },
};
#endif
void apply_volume(void);
#else
extern unsigned char g_gtos_opt_cfg1_value_limits[];
#endif
void menu_play_sfx(int);
int option_clamp_value(int, int, int);

#ifdef VERSION_EU
const char g_eu_bgm_s_25[] __attribute__((aligned(4))) = "26: Goodies";
const char g_eu_bgm_s_24[] __attribute__((aligned(4))) = "25: Quick Menu";
const char g_eu_bgm_s_23[] __attribute__((aligned(4))) = "24: Main Menu";
const char g_eu_bgm_s_22[] __attribute__((aligned(4))) = "23: License";
const char g_eu_bgm_s_21[] __attribute__((aligned(4))) = "22: Result Blonze";
const char g_eu_bgm_s_20[] __attribute__((aligned(4))) = "21: Result Silver";
const char g_eu_bgm_s_19[] __attribute__((aligned(4))) = "20: Result Gold";
const char g_eu_bgm_s_18[] __attribute__((aligned(4))) = "19: World Champ";
const char g_eu_bgm_s_17[] __attribute__((aligned(4))) = "18: Ranking";
const char g_eu_bgm_s_16[] __attribute__((aligned(4))) = "17: Fail";
const char g_eu_bgm_s_15[] __attribute__((aligned(4))) = "16: Winning";
const char g_eu_bgm_s_14[] __attribute__((aligned(4))) = "15: Retire";
const char g_eu_bgm_s_13[] __attribute__((aligned(4))) = "14: Finish3";
const char g_eu_bgm_s_12[] __attribute__((aligned(4))) = "13: Finish2";
const char g_eu_bgm_s_11[] __attribute__((aligned(4))) = "12: Start2";
const char g_eu_bgm_s_10[] __attribute__((aligned(4))) = "11: Start";
const char g_eu_bgm_s_9[] __attribute__((aligned(4))) = "10: - GT3";
const char g_eu_bgm_s_8[] __attribute__((aligned(4))) = "9:  - More Than Loving";
const char g_eu_bgm_s_7[] __attribute__((aligned(4))) = "8:  - Like The Wind";
const char g_eu_bgm_s_6[] __attribute__((aligned(4))) = "7:  - Jazz";
const char g_eu_bgm_s_5[] __attribute__((aligned(4))) = "6:  - Moon Over The Castle";
const char g_eu_bgm_s_4[] __attribute__((aligned(4))) = "5:  - GT2";
const char g_eu_bgm_s_3[] __attribute__((aligned(4))) = "4:  - GT1";
const char g_eu_bgm_s_2[] __attribute__((aligned(4))) = "3:  - Green Monster";
const char g_eu_bgm_s_1[] __attribute__((aligned(4))) = "2:  - No Body";
const char g_eu_bgm_s_0[] __attribute__((aligned(4))) = "1:  - Freedom To Win";
#endif

void option_edit_general(struct OptionInput *input)
{
    int buttons = input->pressed | input->repeated;
    int option = g_gtos_opt_cfg1_cursor;
    int step = 0;
    int limit;
    int value;

    if (buttons & 0x80) {
        menu_play_sfx(0);
        step = -1;
    }
    if (buttons & 0x20) {
        menu_play_sfx(0);
        ++step;
    }
    limit = g_gtos_opt_cfg1_value_limits[option];
    switch (option) {
    case 0: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        value = option_clamp_value((*options)->laps + step, 0, limit);
        (*options)->laps = value;
        (*options)->laps_copy = value;
        break;
    }
    case 1: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        value = option_clamp_value((*options)->tire_damage + step, 0, limit);
        (*options)->tire_damage = value;
        (*options)->tire_damage_copy = value;
        break;
    }
    case 2: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        value = option_clamp_value((*options)->handicap + step, 0, limit);
        (*options)->handicap = value;
        (*options)->handicap_copy = value;
        break;
    }
    case 3: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
#ifdef WESTERN_OPTIONS
        (*options)->music = option_clamp_value((*options)->music + step * 16, 0, limit);
        apply_volume();
#else
        (*options)->music = option_clamp_value((*options)->music + step, 0, limit);
#endif
        break;
    }
    case 4: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
#ifdef WESTERN_OPTIONS
        (*options)->effect = option_clamp_value((*options)->effect + step * 16, 0, limit);
        apply_volume();
#else
        (*options)->effect = option_clamp_value((*options)->effect + step, 0, limit);
#endif
        break;
    }
    case 5: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        (*options)->vibration = option_clamp_value((*options)->vibration + step, 0, limit);
        break;
    }
    }
}
