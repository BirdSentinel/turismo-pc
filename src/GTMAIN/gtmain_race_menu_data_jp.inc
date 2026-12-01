#include "menu.h"
#include "gt_screen_descriptor.h"

extern char k_gtmain_str_start[];
extern char k_gtmain_str_try_again[];
extern char k_gtmain_str_records_ellipsis[];
extern char k_gtmain_str_menu_replay[];
extern char k_gtmain_str_save_replay[];
extern char k_gtmain_str_load_ghost_replay[];
extern char k_gtmain_str_menu_exit[];
extern char k_gtmain_str_check_grid[];
extern char k_gtmain_str_menu_continue[];
extern char k_gtmain_str_next_session[];

extern char k_gtmain_str_single_race[];
extern char k_gtmain_str_time_attack[];
extern char k_gtmain_str_2p_versus[];
extern char k_gtmain_str_time_trial[];
extern char k_gtmain_str_arcade_hifi[];
extern char k_gtmain_str_gt_hifi[];
extern char k_gtmain_str_records[];
extern char k_gtmain_str_get_b_license[];
extern char k_gtmain_str_get_a_license[];
extern char k_gtmain_str_get_ia_license[];
extern char k_gtmain_str_championship[];
extern char k_gtmain_empty_label_str[];
extern char g_jp_str_80092B40[];
int menu_screen_noop();
int quick_menu_update();
int quick_menu_draw();
int race_grid_update(void);
int race_grid_draw(int, int, int, int, int);
int race_grid_init(void);
int course_ranking_update();
int course_ranking_draw();
int ranking_records_init();
int challenge_records_update();
int challenge_records_draw();
int challenge_records_init();
int time_records_update();
int time_records_draw();
int time_records_init();
int quick_menu_hifi_init();
int quick_menu_single_race_init();
int quick_menu_start_init();
int quick_menu_time_attack_init();
int quick_menu_2p_battle_init();
int quick_menu_challenge_init();
int quick_menu_championship_init();

struct ScrollMenuItem g_gtmain_qm_single_race_items[5] = {
    { 1, 0, k_gtmain_str_menu_replay },
    { 1, 4, k_gtmain_str_try_again },
    { 5, 23, k_gtmain_str_check_grid },
    { 5, 5, k_gtmain_str_save_replay },
    { 5, 2, k_gtmain_str_menu_exit },
};
char k_gtmain_qm_single_race_actions[] = { 2, 3, 5, 4, 0, 0, 0, 0 };
struct ScrollMenu g_gtmain_qm_single_race_menu = { 5, 0, 5, 7, g_gtmain_qm_single_race_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_single_race_screen = {
    0x200, k_gtmain_str_single_race, quick_menu_update, quick_menu_draw, quick_menu_single_race_init, menu_screen_noop, 12,
};
struct ScrollMenuItem g_gtmain_race_grid_items[6] = {
    { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str },
    { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str }, { 8, 0, k_gtmain_empty_label_str },
};
struct ScrollMenuScreen g_gtmain_race_grid_menu_screen = {
    { 6, 0, 6, 7, g_gtmain_race_grid_items, 1, 16, 8, 1, 0 }, { 0x200, k_gtmain_str_check_grid,
    race_grid_update, race_grid_draw, race_grid_init, menu_screen_noop, 12 }
};
asm("\t.globl\tg_gtmain_race_grid_screen_desc\ng_gtmain_race_grid_screen_desc = g_gtmain_race_grid_menu_screen + 16\n");
struct ScrollMenuItem g_gtmain_qm_start_items[3] = {
    { 1, 3, k_gtmain_str_start },
    { 1, 7, k_gtmain_str_load_ghost_replay },
    { 5, 0, k_gtmain_str_menu_exit },
};
char k_gtmain_qm_start_actions[] = { 3, 7, 0, 0 };
struct ScrollMenu g_gtmain_qm_start_menu = { 3, 0, 3, 7, g_gtmain_qm_start_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_time_attack_start_screen = {
    0x200, k_gtmain_str_time_attack, quick_menu_update, quick_menu_draw, quick_menu_start_init, menu_screen_noop, 13,
};
struct GTScreenDescriptor g_gtmain_qm_time_trial_start_screen = {
    0x200, k_gtmain_str_time_trial, quick_menu_update, quick_menu_draw, quick_menu_start_init, menu_screen_noop, 4,
};
struct ScrollMenuItem g_gtmain_qm_time_attack_items[6] = {
    { 1, 2, k_gtmain_str_menu_replay },
    { 1, 3, k_gtmain_str_try_again },
    { 5, 6, k_gtmain_str_records_ellipsis },
    { 5, 4, k_gtmain_str_save_replay },
    { 1, 7, k_gtmain_str_load_ghost_replay },
    { 5, 0, k_gtmain_str_menu_exit },
};
char k_gtmain_qm_time_attack_actions[] = { 2, 3, 6, 4, 7, 0, 0, 0 };
struct ScrollMenu g_gtmain_qm_time_attack_menu = { 6, 0, 6, 7, g_gtmain_qm_time_attack_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_time_attack_screen = {
    0x200, k_gtmain_str_time_attack, quick_menu_update, quick_menu_draw, quick_menu_time_attack_init, menu_screen_noop, 13,
};
struct GTScreenDescriptor g_gtmain_qm_time_trial_screen = {
    0x200, k_gtmain_str_time_trial, quick_menu_update, quick_menu_draw, quick_menu_time_attack_init, menu_screen_noop, 4,
};
struct GTScreenDescriptor g_gtmain_course_ranking_screen = {
    0x200, k_gtmain_str_records, course_ranking_update, course_ranking_draw, ranking_records_init, menu_screen_noop, 14,
};
struct GTScreenDescriptor g_gtmain_time_records_screen = {
    0x200, k_gtmain_str_records, time_records_update, time_records_draw, time_records_init, menu_screen_noop, 14,
};
struct ScrollMenuItem g_gtmain_qm_2p_vs_items[4] = {
    { 1, 2, k_gtmain_str_menu_replay },
    { 1, 3, k_gtmain_str_try_again },
    { 5, 4, k_gtmain_str_save_replay },
    { 5, 0, k_gtmain_str_menu_exit },
};
char k_gtmain_qm_2p_battle_actions[] = { 2, 3, 4, 0 };
struct ScrollMenu g_gtmain_qm_2p_vs_menu = { 4, 0, 4, 7, g_gtmain_qm_2p_vs_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_2p_vs_screen = {
    0x200, k_gtmain_str_2p_versus, quick_menu_update, quick_menu_draw, quick_menu_2p_battle_init, menu_screen_noop, 14,
};
struct ScrollMenuItem g_gtmain_qm_challenge_items[5] = {
    { 1, 2, k_gtmain_str_menu_replay },
    { 1, 3, k_gtmain_str_try_again },
    { 5, 8, k_gtmain_str_records_ellipsis },
    { 5, 4, k_gtmain_str_save_replay },
    { 5, 0, k_gtmain_str_menu_exit },
};
char k_gtmain_qm_challenge_actions[] = { 2, 3, 8, 4, 0, 0, 0, 0 };
struct ScrollMenu g_gtmain_qm_challenge_menu = { 5, 0, 5, 7, g_gtmain_qm_challenge_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_challenge_screen = {
    0x200, g_jp_str_80092B40, quick_menu_update, quick_menu_draw, quick_menu_challenge_init, menu_screen_noop, 22,
};
struct GTScreenDescriptor g_gtmain_challenge_records_screen = {
    0x200, k_gtmain_str_records, challenge_records_update, challenge_records_draw, challenge_records_init, menu_screen_noop, 14,
};
struct ScrollMenuItem g_gtmain_qm_championship_next_items[3] = {
    { 1, 2, k_gtmain_str_menu_replay },
    { 1, 3, k_gtmain_str_next_session },
    { 5, 4, k_gtmain_str_save_replay },
};
char k_gtmain_qm_championship_next_actions[] = { 2, 3, 4, 0 };
struct ScrollMenuItem g_gtmain_qm_championship_end_items[3] = {
    { 1, 2, k_gtmain_str_menu_replay },
    { 5, 4, k_gtmain_str_save_replay },
    { 5, 2, k_gtmain_str_menu_continue },
};
char k_gtmain_qm_championship_end_actions[] = { 2, 4, 3, 0 };
struct ScrollMenu g_gtmain_qm_championship_menu = { 3, 0, 3, 7, g_gtmain_qm_championship_next_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_championship_screen = {
    0x200, k_gtmain_str_championship, quick_menu_update, quick_menu_draw, quick_menu_championship_init, menu_screen_noop, 23,
};
struct ScrollMenuItem g_gtmain_qm_hifi_items[5] = {
    { 1, 2, k_gtmain_str_menu_replay },
    { 1, 3, k_gtmain_str_try_again },
    { 5, 6, k_gtmain_str_records_ellipsis },
    { 5, 4, k_gtmain_str_save_replay },
    { 5, 0, k_gtmain_str_menu_exit },
};
char k_gtmain_qm_hifi_actions[] = { 2, 3, 6, 4, 0, 0, 0, 0 };
struct ScrollMenu g_gtmain_qm_hifi_menu = { 5, 0, 5, 7, g_gtmain_qm_hifi_items, 1, 15, 2, 1, 0 };
struct GTScreenDescriptor g_gtmain_qm_arcade_hifi_screen = {
    0x200, k_gtmain_str_arcade_hifi, quick_menu_update, quick_menu_draw, quick_menu_hifi_init, menu_screen_noop, 24,
};
struct GTScreenDescriptor g_gtmain_qm_gt_hifi_screen = {
    0x200, k_gtmain_str_gt_hifi, quick_menu_update, quick_menu_draw, quick_menu_hifi_init, menu_screen_noop, 24,
};
asm("\t.globl\tg_gtmain_qm_challenge_title_ptr\ng_gtmain_qm_challenge_title_ptr = g_gtmain_qm_challenge_screen + 4\n"
    "\t.globl\tg_gtmain_challenge_records_title_ptr\ng_gtmain_challenge_records_title_ptr = g_gtmain_challenge_records_screen + 4\n");
char g_gtmain_license_result_assets_loaded[4] = { 0 };
char *license_acquired_titles[3] = { k_gtmain_str_get_b_license, k_gtmain_str_get_a_license, k_gtmain_str_get_ia_license };
char k_gtmain_license_result_medal_palettes[8] = { 4, 1, 21, 1, 20, 1, 19, 1 };
char license_acquired_title_palettes[3][2] = { { 0, 3 }, { 6, 3 }, { 2, 3 } };
