typedef struct {
    int *purse;
    int event_tables[5];
} ChampEventPurseEntry;


extern int g_gtmain_sunday_cup_purse[];
extern char *g_gtmain_sunday_cup_opponent_cars[];
extern char *g_gtmain_champ_prize_car_table[];
extern char *g_gtmain_clubman_cup_courses[];
extern int g_gtmain_clubman_cup_purse[];
extern char *g_gtmain_clubman_cup_opponent_cars[];
extern char *g_gtmain_gt_cup_courses[];
extern int g_gtmain_gt_cup_purse[];
extern char *g_gtmain_gt_cup_opponent_cars[];
extern char *g_gtmain_world_enduro_spot_courses[];
extern int g_gtmain_world_cup_purse[];
extern char *g_gtmain_world_cup_opponent_cars[];
extern char *g_gtmain_tuned_cup_courses[];
extern int g_gtmain_tuned_cup_purse[];
extern char *g_gtmain_tuned_cup_opponent_cars[];
extern char *g_gtmain_normal_cup_courses[];
extern int g_gtmain_normal_cup_purse[];
extern char *g_gtmain_normal_cup_opponent_cars[];
extern char *g_gtmain_lightweight_cup_courses[];
extern int g_gtmain_lightweight_cup_purse[];
extern char *g_gtmain_lightweight_cup_cars[];
extern char *g_gtmain_ff_cup_courses[];
extern int g_gtmain_ff_cup_purse[];
extern char *g_gtmain_ff_cup_opponent_cars[];
extern char *g_gtmain_fr_cup_courses[];
extern int g_gtmain_fr_cup_purse[];
extern char *g_gtmain_fr_cup_opponent_cars[];
extern char *g_gtmain_4wd_cup_courses[];
extern int g_gtmain_4wd_cup_purse[];
extern char *g_gtmain_4wd_cup_opponent_cars[];
extern int g_gtmain_spot_race_1_purse[];
extern char *g_gtmain_arcade_class_b_cars[];
extern int g_gtmain_spot_race_2_purse[];
extern int g_gtmain_spot_race_3_purse[];
extern char *g_gtmain_arcade_class_c_cars[];
extern int g_gtmain_spot_race_4_purse[];
extern char *g_gtmain_arcade_class_a_cars[];
extern int g_gtmain_spot_race_5_purse[];
extern char *g_gtmain_megaspeed_sunday_courses[];
extern int g_gtmain_mega_speed_cup_purse[];
extern char *g_gtmain_mega_speed_opponent_cars[];
extern char *g_gtmain_us_jp_cup_courses[];
extern int g_gtmain_us_jp_cup_purse[];
extern char *g_gtmain_us_jp_cup_opponent_cars[];
extern char *g_gtmain_uk_jp_cup_courses[];
extern int g_gtmain_uk_jp_cup_purse[];
extern char *g_gtmain_uk_jp_cup_opponent_cars[];
extern char *g_gtmain_uk_us_cup_courses[];
extern int g_gtmain_uk_us_cup_purse[];
extern char *g_gtmain_uk_us_cup_opponent_cars[];
extern int g_gtmain_gv300_enduro_purse[];
extern char *g_gtmain_gv300_enduro_cars[];
extern int g_gtmain_ssr11_enduro_purses[];
extern char *g_gtmain_ssr11_enduro_cars[];
#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_ff_cup_target_times[3] = { 86030, 73670, 134866 };
#else
int g_gtmain_ff_cup_target_times[3] = { 87052, 75320, 137087 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_fr_cup_target_times[3] = { 72579, 83398, 120292 };
#else
int g_gtmain_fr_cup_target_times[3] = { 72200, 82745, 120184 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_4wd_cup_target_times[3] = { 92799, 116627, 86861 };
#else
int g_gtmain_4wd_cup_target_times[3] = { 94733, 119794, 89661 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_normal_cup_target_times[5] = { 57427, 105212, 57097, 73712, 116744 };
#else
int g_gtmain_normal_cup_target_times[5] = { 57765, 106231, 51103, 74112, 118242 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_tuned_cup_target_times[5] = { 41634, 75375, 60370, 87368, 136110 };
#else
int g_gtmain_tuned_cup_target_times[5] = { 42404, 76176, 62814, 88572, 139284 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_lightweight_cup_target_times[3] = { 40648, 57888, 84116 };
#else
int g_gtmain_lightweight_cup_target_times[3] = { 40918, 60723, 85712 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_us_jp_cup_target_times[5] = { 82830, 79135, 55870, 62135, 116100 };
#else
int g_gtmain_us_jp_cup_target_times[5] = { 80949, 79176, 56165, 62595, 112730 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_uk_jp_cup_target_times[5] = { 83601, 80237, 56841, 63588, 116171 };
#else
int g_gtmain_uk_jp_cup_target_times[5] = { 80949, 79176, 56165, 62595, 112730 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_uk_us_cup_target_times[5] = { 82831, 79135, 56841, 63991, 116100 };
#else
int g_gtmain_uk_us_cup_target_times[5] = { 80949, 79176, 56165, 62595, 112730 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_mega_speed_target_times[3] = { 54700, 62115, 55969 };
#else
int g_gtmain_mega_speed_target_times[3] = { 54625, 62070, 55714 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_sunday_cup_target_times[3] = { 45760, 74434, 83068 };
#else
int g_gtmain_sunday_cup_target_times[3] = { 41926, 73768, 79156 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_clubman_cup_target_times[3] = { 81918, 56996, 93163 };
#else
int g_gtmain_clubman_cup_target_times[3] = { 80611, 57576, 93433 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_gt_cup_target_times[4] = { 110025, 75621, 82872, 86853 };
#else
int g_gtmain_gt_cup_target_times[4] = { 110937, 76345, 84388, 86632 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_world_enduro_spot_times[14] = {
    54315, 80830, 101611, 77239, 70114, 112595, 104477, 116439,
    120448, 72393, 78750, 45560, 101287, 95039,
};
#else
int g_gtmain_world_enduro_spot_times[14] = {
    54284, 80907, 100389, 78194, 69579, 112728, 102334, 112728,
    118242, 74482, 81167, 44727, 98977, 95234,
};
#endif

/* The purse view starts after the first event's course list pointer. */
extern char *g_gtmain_megaspeed_sunday_courses[8];
static char **first_event_courses = &g_gtmain_megaspeed_sunday_courses[4];
asm("\t.globl g_gtmain_champ_event_table\ng_gtmain_champ_event_table = first_event_courses\n");
ChampEventPurseEntry g_gtmain_champ_event_purses[21] = {
    {
        (void *)&g_gtmain_sunday_cup_purse,
        {
            (int)&g_gtmain_sunday_cup_target_times,
            (int)&g_gtmain_sunday_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (136)),
            2,
            (int)&g_gtmain_clubman_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_clubman_cup_purse,
        {
            (int)&g_gtmain_clubman_cup_target_times,
            (int)&g_gtmain_clubman_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (144)),
            2,
            (int)&g_gtmain_gt_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_gt_cup_purse,
        {
            (int)&g_gtmain_gt_cup_target_times,
            (int)&g_gtmain_gt_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (152)),
            3,
            (int)&g_gtmain_world_enduro_spot_courses,
        },
    },
    {
        (void *)&g_gtmain_world_cup_purse,
        {
            (int)&g_gtmain_world_enduro_spot_times,
            (int)&g_gtmain_world_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (160)),
            3,
            (int)&g_gtmain_tuned_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_tuned_cup_purse,
        {
            (int)&g_gtmain_tuned_cup_target_times, (int)&g_gtmain_tuned_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (64)), 5,
            (int)&g_gtmain_normal_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_normal_cup_purse,
        {
            (int)&g_gtmain_normal_cup_target_times, (int)&g_gtmain_normal_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (52)), 5,
            (int)&g_gtmain_lightweight_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_lightweight_cup_purse,
        {
            (int)&g_gtmain_lightweight_cup_target_times, (int)&g_gtmain_lightweight_cup_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (76)), 2,
            (int)&g_gtmain_ff_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_ff_cup_purse,
        {
            (int)&g_gtmain_ff_cup_target_times, (int)&g_gtmain_ff_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (16)), 2,
            (int)&g_gtmain_fr_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_fr_cup_purse,
        {
            (int)&g_gtmain_fr_cup_target_times, (int)&g_gtmain_fr_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (28)), 2,
            (int)&g_gtmain_4wd_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_4wd_cup_purse,
        {
            (int)&g_gtmain_4wd_cup_target_times, (int)&g_gtmain_4wd_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (40)), 2,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (52)),
        },
    },
    {
        (void *)&g_gtmain_spot_race_1_purse,
        {
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_times + (36)), (int)&g_gtmain_arcade_class_b_cars,
            0, 2,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (60)),
        },
    },
    {
        (void *)&g_gtmain_spot_race_2_purse,
        {
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_times + (40)), (int)&g_gtmain_arcade_class_b_cars,
            0, 2,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (68)),
        },
    },
    {
        (void *)&g_gtmain_spot_race_3_purse,
        {
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_times + (44)), (int)&g_gtmain_arcade_class_c_cars,
            0, 2,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (76)),
        },
    },
    {
        (void *)&g_gtmain_spot_race_4_purse,
        {
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_times + (48)), (int)&g_gtmain_arcade_class_a_cars,
            0, 2,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (84)),
        },
    },
    {
        (void *)&g_gtmain_spot_race_5_purse,
        { (int)((unsigned char *)&g_gtmain_world_enduro_spot_times + (52)), (int)&g_gtmain_arcade_class_c_cars, 0, 2, (int)&g_gtmain_megaspeed_sunday_courses },
    },
    {
        (void *)&g_gtmain_mega_speed_cup_purse,
        {
            (int)&g_gtmain_mega_speed_target_times,
            (int)&g_gtmain_mega_speed_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (124)),
            2,
            (int)&g_gtmain_us_jp_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_us_jp_cup_purse,
        {
            (int)&g_gtmain_us_jp_cup_target_times, (int)&g_gtmain_us_jp_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (88)), 3,
            (int)&g_gtmain_uk_jp_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_uk_jp_cup_purse,
        {
            (int)&g_gtmain_uk_jp_cup_target_times,
            (int)&g_gtmain_uk_jp_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (100)),
            3,
            (int)&g_gtmain_uk_us_cup_courses,
        },
    },
    {
        (void *)&g_gtmain_uk_us_cup_purse,
        {
            (int)&g_gtmain_uk_us_cup_target_times,
            (int)&g_gtmain_uk_us_cup_opponent_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (112)),
            3,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (28)),
        },
    },
    {
        (void *)&g_gtmain_gv300_enduro_purse,
        {
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_times + (24)),
            (int)&g_gtmain_gv300_enduro_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (164)),
            60,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (36)),
        },
    },
    {
        (void *)&g_gtmain_ssr11_enduro_purses,
        {
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_times + (28)),
            (int)&g_gtmain_ssr11_enduro_cars,
            (int)((unsigned char *)&g_gtmain_champ_prize_car_table + (172)),
            30,
            (int)((unsigned char *)&g_gtmain_world_enduro_spot_courses + (44)),
        },
    },
};
struct LastRaceEvent {
    int *purse;
    int *best_times;
    char **opponents;
    char **awards;
    int requirement;
} last_race_event = {
    &g_gtmain_ssr11_enduro_purses[9], &g_gtmain_world_enduro_spot_times[8],
#if defined(VERSION_US) || defined(VERSION_EU)
    &g_gtmain_ssr11_enduro_cars[13],
#else
    &g_gtmain_ssr11_enduro_cars[14],
#endif
    &g_gtmain_champ_prize_car_table[45], 30
};

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_eu_hud_locale_text_bank[];
const char *speed_test_titles[3] = { g_gtmain_eu_hud_locale_text_bank + 0x1c, g_gtmain_eu_hud_locale_text_bank + 0x15, g_gtmain_eu_hud_locale_text_bank + 0x183 };
#else
extern const char k_gtmain_speed_test_400m_label[], k_gtmain_speed_test_1000m_label[], k_gtmain_speed_test_max_label[];
const char *speed_test_titles[3] = { k_gtmain_speed_test_400m_label, k_gtmain_speed_test_1000m_label, k_gtmain_speed_test_max_label };
#endif
asm("\t.globl g_gtmain_speed_test_title_ptrs\ng_gtmain_speed_test_title_ptrs = speed_test_titles\n");
int g_gtmain_active_vis_block_idx = 0;
extern char g_gtmain_player_finish_rank;
extern int g_gtmain_player_credits;
extern int g_gtmain_active_series_or_license_class;
void prize_result_menu(int, int, int, int, int);

void award_race_credits(int is_final)
{
    unsigned int idx;
    int v2;
    int *table;
    int amount;
    int total;

    idx = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    v2 = g_gtmain_player_finish_rank;
    table = g_gtmain_champ_event_purses[idx].purse;
    amount = 0;
    if (is_final == 0) {
        if (v2 == 0) {
            amount = table[0];
        }
    } else {
        amount = table[v2 + 1];
    }
    total = g_gtmain_player_credits + amount;
    if (total >= 2000000000) {
        total = 2000000000;
    }
    g_gtmain_player_credits = total;
    prize_result_menu(is_final, v2, amount, total, 0);
}


asm("\t.globl g_gtmain_champ_event_times_view\ng_gtmain_champ_event_times_view = g_gtmain_champ_event_purses + 4\n"
    "\t.globl g_gtmain_champ_event_opponents_view\ng_gtmain_champ_event_opponents_view = g_gtmain_champ_event_purses + 8\n");
