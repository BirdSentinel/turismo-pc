/* The race result screens' descriptors and the routines that open them: each makes its
   screen the menu's first and hands the run's records to arc_result_menu. */
#include <sys/types.h>
#include <stdio.h>
#include "gt_screen_descriptor.h"
#include "record_entry.h"
extern struct GTScreenDescriptor result_screen;
int arc_result_menu(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total, int mode, int arg8, int give_machine);
void race_menu_set_initial_screen();

int show_hifi_time_attack_result(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, rank, lap_records, total_records, laps, lap_count, total, 6, 0x18, 0);
}

void show_arcade_race_result(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total, int give_machine)
{
    race_menu_set_initial_screen((int)&result_screen);
    arc_result_menu(new_record, rank, lap_records, total_records, laps, lap_count, total, 0, 0xc, give_machine);
}

int show_time_attack_result(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, rank, lap_records, total_records, laps, lap_count, total, 1, 0xd, 0);
}

int show_time_trial_result(int new_record, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, 0, lap_records, total_records, laps, lap_count, total, 7, 4, 0);
}

int show_hifi_time_trial_result(int new_record, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, 0, lap_records, total_records, laps, lap_count, total, 8, 0x18, 0);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_results_title[];
#else
extern char k_gtmain_str_result[];
#endif

int result_update(void);
int result_screen_draw(int, int, int, int, int);
int result_screen_init(void);
int menu_screen_noop(void);

struct GTScreenDescriptor result_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_results_title,
#else
    k_gtmain_str_result,
#endif
    result_update,
    result_screen_draw,
    result_screen_init,
    menu_screen_noop,
    12,
};

#if defined(VERSION_US) || defined(VERSION_EU)
int vs_result_update();
int vs_result_draw();
int vs_result_init();
struct GTScreenDescriptor vs_result_screen = {
    0x200, g_gtmain_str_results_title, vs_result_update, vs_result_draw, vs_result_init, menu_screen_noop, 14,
};
#else
char vs_result_screen[28] = {
    0x00, 0x02, 0x00, 0x00, 0x70, 0x28, 0x09, 0x80, 0xdc, 0x25, 0x03, 0x80, 0xf0, 0x26, 0x03, 0x80,
    0x4c, 0x28, 0x03, 0x80, 0x8c, 0x55, 0x03, 0x80, 0x0e, 0x00, 0x00, 0x00,
};
#endif

void show_vs_battle_result(int winner, int record, int time)
{
    race_menu_set_initial_screen((int)&vs_result_screen);
    arc_result_menu(winner, 0, record, record, (int)&time, 1, time, 2, 0xe, 0);
}

/* record is the event's best lap, qualify and final entries in that order. */
void show_championship_race_result(int new_record, int rank, int unused, int final, RecordEntry *record, int laps, int lap_count, int total, int give_machine)
{
    RecordEntry *race;

    if (final != 0) {
        printf("final\n");
        race = record + 2;
    } else {
        printf("qualify\n");
        race = record + 1;
    }
    race_menu_set_initial_screen((int)&result_screen);
    arc_result_menu(new_record, rank, (int)record, (int)race, laps, lap_count, total, 5, 0x17, give_machine);
}

int speed_test_result_update(void);
int speed_test_result_draw(int, int, int, int, int);
int speed_test_result_init(void);
struct GTScreenDescriptor speed_test_results_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_results_title,
#else
    k_gtmain_str_result,
#endif
    speed_test_result_update, speed_test_result_draw, speed_test_result_init, menu_screen_noop, 22,
};
/* kept: speed_test_result_init stores the title through this scalar alias; through the field,
   GCC holds the field's address in a register across both stores. */
asm("\t.globl g_gtmain_speed_test_result_title_ptr\ng_gtmain_speed_test_result_title_ptr = speed_test_results_screen + 4\n");

extern char g_jp_str_80092890[];
int name_entry_update(void);
int name_entry_draw(int, int, int, int, int);
int name_entry_init(void);
struct GTScreenDescriptor name_entry_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_results_title + 0x22,
#else
    g_jp_str_80092890,
#endif
    name_entry_update,
    name_entry_draw,
    name_entry_init, menu_screen_noop, 12,
};
