typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    unsigned char f3;
    unsigned char f4;
    unsigned char f5;
} RaceSessionSettings;

int g_gtmain_car_render_sort_head = 0;

char g_gtmain_default_race_params[32] = {
    100, 100, 100, 100, 100, 100, 100, 100,
    100, 100, 100, 100, 100, 100, 100, 100,
    100, 1,
};

#if defined(VERSION_US)
unsigned char g_gtmain_us_cup_param_offsets_lo[10] = { 0, 3, 6, 10, 16, 21, 26, 29, 32, 35 };
unsigned char g_gtmain_us_cup_param_offsets_hi[7] = { 43, 46, 51, 56, 61, 62, 63 };
#define TBL_1F81C_A g_gtmain_us_cup_param_offsets_lo
#define TBL_1F81C_B g_gtmain_us_cup_param_offsets_hi
#elif defined(VERSION_EU)
unsigned char g_gtmain_eu_cup_param_offsets_lo[10] = { 0, 3, 6, 10, 16, 21, 26, 29, 32, 35 };
unsigned char g_gtmain_eu_cup_param_offsets_hi[7] = { 43, 46, 51, 56, 61, 62, 63 };
#define TBL_1F81C_A g_gtmain_eu_cup_param_offsets_lo
#define TBL_1F81C_B g_gtmain_eu_cup_param_offsets_hi
#else
unsigned char g_gtmain_jp_cup_param_offsets_lo[10] = { 0, 3, 6, 10, 16, 21, 26, 29, 32, 35 };
unsigned char g_gtmain_jp_cup_param_offsets_hi[7] = { 43, 46, 51, 56, 61, 62, 63 };
#define TBL_1F81C_A g_gtmain_jp_cup_param_offsets_lo
#define TBL_1F81C_B g_gtmain_jp_cup_param_offsets_hi
#endif
extern unsigned char g_gtmain_course_ranking_idx;
extern char g_gtmain_session_settings[];

int current_race_param_index(void)
{
    switch (((RaceSessionSettings *)g_gtmain_session_settings)->f0) {
    case 1:
        if (((RaceSessionSettings *)g_gtmain_session_settings)->f1 != 0) {
            return -1;
        }
        {
            int base = (((RaceSessionSettings *)g_gtmain_session_settings)->f5 << 3) + 0x40;
            return g_gtmain_course_ranking_idx + base;
        }
    case 2:
        if (((RaceSessionSettings *)g_gtmain_session_settings)->f1 != 3) {
            return -1;
        }
        switch (((RaceSessionSettings *)g_gtmain_session_settings)->f4) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9:
            return TBL_1F81C_A[((RaceSessionSettings *)g_gtmain_session_settings)->f4] + ((RaceSessionSettings *)g_gtmain_session_settings)->f5;
        case 10: case 11: case 12: case 13: case 14:
            return ((RaceSessionSettings *)g_gtmain_session_settings)->f4 + 0x1c;
        case 15: case 16: case 17: case 18: case 19: case 20: case 21:
            return TBL_1F81C_B[((RaceSessionSettings *)g_gtmain_session_settings)->f4 - 15] + ((RaceSessionSettings *)g_gtmain_session_settings)->f5;
        default:
            return -1;
        }
    default:
        return -1;
    }
}
