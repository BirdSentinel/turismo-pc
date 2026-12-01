/* Western race menu records and the labels in the localized string arena. */
extern char g_gtmain_str_menu_records[], g_gtmain_str_menu_start[], g_gtmain_str_menu_ghost[], k_gtmain_empty_label_str[];
extern char g_gtmain_str_congratulations[];
#ifdef VERSION_US
extern char g_gtmain_us_str_end_menu_base[], g_gtmain_us_str_challenge_400m[];
#define MENU_TITLES g_gtmain_us_str_end_menu_base
#define CHAMPIONSHIP_TITLE g_gtmain_us_str_challenge_400m
#else
extern char g_gtmain_eu_str_end_menu_base[], g_gtmain_eu_str_challenge_400m[];
#define MENU_TITLES g_gtmain_eu_str_end_menu_base
#define CHAMPIONSHIP_TITLE g_gtmain_eu_str_challenge_400m
#endif

int menu_screen_noop(void);
int quick_menu_update();
int quick_menu_draw();
int race_grid_update(void);
int race_grid_draw(int, int, int, int, int);
int race_grid_init(void);
int course_ranking_update(void);
int course_ranking_draw(void *, int, int, int, int);
int ranking_records_init(void);
int challenge_records_update();
int challenge_records_draw();
int challenge_records_init();
int time_records_update(void);
int time_records_draw(int, int, int, int, int);
int time_records_init(void);
int quick_menu_hifi_init(void);
int quick_menu_single_race_init(void);
int quick_menu_start_init(void);
int quick_menu_time_attack_init(void);
int quick_menu_2p_battle_init(void);
int quick_menu_challenge_init(void);
int quick_menu_championship_init(void);

#define MENU_LABEL_14   (g_gtmain_str_menu_records + 0x14)
#define MENU_LABEL_SAVE     (g_gtmain_str_menu_start + 9)
#define MENU_LABEL_08   (g_gtmain_str_menu_records + 8)
#define MENU_LABEL_22  (g_gtmain_str_menu_records + 0x22)
#define MENU_LABEL_3C (g_gtmain_str_menu_records + 0x3c)
#define MENU_LABEL_60     (g_gtmain_str_menu_records + 0x60)

struct ScrollMenuItem g_gtmain_qm_single_race_items[5] = {
    { 1, 0, MENU_LABEL_14 },
    { 1, 4, MENU_LABEL_SAVE },
    { 5, 23, g_gtmain_str_menu_records + 0x68 },
    { 5, 5, MENU_LABEL_22 },
    { 5, 2, MENU_LABEL_60 },
};
char k_gtmain_qm_single_race_actions[8] = { 2, 3, 6, 5, 0 };
struct ScrollMenu g_gtmain_qm_single_race_menu = { 5, 0, 5, 7, g_gtmain_qm_single_race_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_single_race_screen = {
    0x200, MENU_TITLES + 5, quick_menu_update, quick_menu_draw, quick_menu_single_race_init, menu_screen_noop, 12,
};
struct ScrollMenuItem g_gtmain_race_grid_items[6] = {
    { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str },
    { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str },
};
struct ScrollMenuScreen g_gtmain_race_grid_menu_screen = {
    { 6, 0, 6, 7, g_gtmain_race_grid_items, 1, 16, 8, 1, 0 }, { 0x200, g_gtmain_str_menu_records + 0x81,
    race_grid_update, race_grid_draw, race_grid_init, menu_screen_noop, 12 }
};
struct ScrollMenuItem g_gtmain_qm_start_items[3] = {
    { 1, 3, g_gtmain_str_menu_start },
    { 1, 8, MENU_LABEL_3C },
    { 5, 0, MENU_LABEL_60 },
};
char k_gtmain_qm_start_actions[4] = { 3, 8, 0, 0 };
struct ScrollMenu g_gtmain_qm_start_menu = { 3, 0, 3, 7, g_gtmain_qm_start_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_time_attack_start_screen = {
    0x200, MENU_TITLES + 0x16, quick_menu_update, quick_menu_draw, quick_menu_start_init, menu_screen_noop, 13,
};
struct GTScreenDescriptor g_gtmain_qm_time_trial_start_screen = {
    0x200, MENU_TITLES + 0x38, quick_menu_update, quick_menu_draw, quick_menu_start_init, menu_screen_noop, 4,
};
struct ScrollMenuItem g_gtmain_qm_time_attack_items[7] = {
    { 1, 2, MENU_LABEL_14 },
    { 1, 3, MENU_LABEL_SAVE },
    { 1, 4, g_gtmain_str_menu_ghost },
    { 5, 7, MENU_LABEL_08 },
    { 5, 5, MENU_LABEL_22 },
    { 1, 8, MENU_LABEL_3C },
    { 5, 0, MENU_LABEL_60 },
};
char k_gtmain_qm_time_attack_actions[8] = { 2, 3, 4, 7, 5, 8, 0, 0 };
struct ScrollMenu g_gtmain_qm_time_attack_menu = { 7, 0, 7, 7, g_gtmain_qm_time_attack_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_time_attack_screen = {
    0x200, MENU_TITLES + 0x16, quick_menu_update, quick_menu_draw, quick_menu_time_attack_init, menu_screen_noop, 13,
};
struct GTScreenDescriptor g_gtmain_qm_time_trial_screen = {
    0x200, MENU_TITLES + 0x38, quick_menu_update, quick_menu_draw, quick_menu_time_attack_init, menu_screen_noop, 4,
};
struct GTScreenDescriptor g_gtmain_course_ranking_screen = {
    0x200, g_gtmain_str_menu_records, course_ranking_update, course_ranking_draw, ranking_records_init, menu_screen_noop, 14,
};
struct GTScreenDescriptor g_gtmain_time_records_screen = {
    0x200, g_gtmain_str_menu_records, time_records_update, time_records_draw, time_records_init, menu_screen_noop, 14,
};
struct ScrollMenuItem g_gtmain_qm_2p_vs_items[4] = {
    { 1, 2, MENU_LABEL_14 },
    { 1, 3, MENU_LABEL_SAVE },
    { 5, 5, MENU_LABEL_22 },
    { 5, 0, MENU_LABEL_60 },
};
char k_gtmain_qm_2p_battle_actions[4] = { 2, 3, 5, 0 };
struct ScrollMenu g_gtmain_qm_2p_vs_menu = { 4, 0, 4, 7, g_gtmain_qm_2p_vs_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_2p_vs_screen = {
    0x200, MENU_TITLES + 0x27, quick_menu_update, quick_menu_draw, quick_menu_2p_battle_init, menu_screen_noop, 14,
};
struct ScrollMenuItem g_gtmain_qm_challenge_items[5] = {
    { 1, 2, MENU_LABEL_14 },
    { 1, 3, MENU_LABEL_SAVE },
    { 5, 9, MENU_LABEL_08 },
    { 5, 5, MENU_LABEL_22 },
    { 5, 0, MENU_LABEL_60 },
};
char k_gtmain_qm_challenge_actions[8] = { 2, 3, 9, 5, 0 };
struct ScrollMenu g_gtmain_qm_challenge_menu = { 5, 0, 5, 7, g_gtmain_qm_challenge_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_challenge_screen = {
    0x200, CHAMPIONSHIP_TITLE, quick_menu_update, quick_menu_draw, quick_menu_challenge_init, menu_screen_noop, 22,
};
struct GTScreenDescriptor g_gtmain_challenge_records_screen = {
    0x200, g_gtmain_str_menu_records, challenge_records_update, challenge_records_draw, challenge_records_init, menu_screen_noop, 14,
};
struct ScrollMenuItem g_gtmain_qm_championship_next_items[3] = {
    { 1, 2, MENU_LABEL_14 },
    { 1, 3, CHAMPIONSHIP_TITLE + 0xe6 },
    { 5, 5, MENU_LABEL_22 },
};
char k_gtmain_qm_championship_next_actions[4] = { 2, 3, 5, 0 };
struct ScrollMenuItem g_gtmain_qm_championship_end_items[3] = {
    { 1, 2, MENU_LABEL_14 },
    { 5, 5, MENU_LABEL_22 },
    { 5, 2, g_gtmain_str_menu_records + 0xad },
};
char k_gtmain_qm_championship_end_actions[4] = { 2, 5, 3, 0 };
struct ScrollMenu g_gtmain_qm_championship_menu = { 3, 0, 3, 7, g_gtmain_qm_championship_next_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_championship_screen = {
    0x200, CHAMPIONSHIP_TITLE + 0xd8, quick_menu_update, quick_menu_draw, quick_menu_championship_init, menu_screen_noop, 23,
};
struct ScrollMenuItem g_gtmain_qm_hifi_items[5] = {
    { 1, 2, MENU_LABEL_14 },
    { 1, 3, MENU_LABEL_SAVE },
    { 5, 7, MENU_LABEL_08 },
    { 5, 5, MENU_LABEL_22 },
    { 5, 0, MENU_LABEL_60 },
};
char k_gtmain_qm_hifi_actions[8] = { 2, 3, 7, 5, 0 };
struct ScrollMenu g_gtmain_qm_hifi_menu = { 5, 0, 5, 7, g_gtmain_qm_hifi_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_arcade_hifi_screen = {
    0x200, MENU_TITLES + 0x49, quick_menu_update, quick_menu_draw, quick_menu_hifi_init, menu_screen_noop, 24,
};
struct GTScreenDescriptor g_gtmain_qm_gt_hifi_screen = {
    0x200, MENU_TITLES + 0x57, quick_menu_update, quick_menu_draw, quick_menu_hifi_init, menu_screen_noop, 24,
};
char g_gtmain_license_result_assets_loaded[4] = { 0 };
char *license_acquired_titles[3] = { g_gtmain_str_congratulations + 0x18, g_gtmain_str_congratulations + 0x32, g_gtmain_str_congratulations + 0x4c };
char k_gtmain_license_result_medal_palettes[8] = { 4, 1, 21, 1, 20, 1, 19, 1 };
char license_acquired_title_palettes[3][2] = { { 0, 3 }, { 6, 3 }, { 2, 3 } };
asm("\t.globl g_gtmain_race_grid_screen_desc\ng_gtmain_race_grid_screen_desc = g_gtmain_race_grid_menu_screen + 16\n"
    "\t.globl g_gtmain_qm_challenge_title_ptr\ng_gtmain_qm_challenge_title_ptr = g_gtmain_qm_challenge_screen + 4\n"
    "\t.globl g_gtmain_challenge_records_title_ptr\ng_gtmain_challenge_records_title_ptr = g_gtmain_challenge_records_screen + 4\n");
