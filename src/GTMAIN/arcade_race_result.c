#include "arcade_unlock.h"

#include "lap_times.h"
#include "race_entry.h"

extern int g_gtmain_arcade_class_idx;
extern int g_gtmain_race_lap_limit;
extern int next_exe;
extern unsigned char g_gtmain_course_ranking_idx;
extern char g_gtmain_player_finish_rank;
extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_best_total_record_ms;
extern int g_gtmain_new_best_lap_flag;
extern int g_gtmain_new_total_record_flag;
extern char g_gtmain_arcade_progress_records[];
void show_arcade_race_result();
int all_arcade_tracks_cleared_normal();
int all_arcade_tracks_cleared_hard();

struct SavePlayer {
    int before_record_padding;
    int value;
    unsigned short value2;
    char tail_padding[10];
};
struct SaveState {
    struct SavePlayer players[8][2];
    char pad[1980];
    unsigned char flags[8][4];
    char after_flags_padding[161];
    unsigned char shift;
#if defined(VERSION_US) || defined(VERSION_EU)
    char after_shift_padding[230];
#else
    char after_shift_padding[226];
#endif
    int value;
};
int arcade_race_result(void)
{
    int player = g_gtmain_course_ranking_idx;
    int after = 0;
    int before = 0;
    int changed = 0;
    struct SaveState *save = (struct SaveState *)g_gtmain_arcade_progress_records;
    int *value = &save->value;
    struct SavePlayer *first = save->players[player];
    struct SavePlayer *second = first + 1;
    int mask;
    char *lap_times;
    int mode;
    int setting;
    int total;

    if (g_gtmain_player_finish_rank == 0) {
        int oldA = arcade_entry_unlocked(player);
        int oldC, newA, newC;
        unsigned char *flags;
        unsigned char *sp;
        int index, shift;
        before = all_arcade_tracks_cleared_normal();
        oldC = all_arcade_tracks_cleared_hard();
        flags = (unsigned char *)save + g_gtmain_course_ranking_idx * 4;
        flags += 2300;
        index = (*(unsigned char *)&g_gtmain_arcade_class_idx);
        sp = &save->shift;
        shift = *sp;
        flags[index] |= 1 << shift;
        newA = arcade_entry_unlocked(g_gtmain_course_ranking_idx);
        after = all_arcade_tracks_cleared_normal();
        newC = all_arcade_tracks_cleared_hard();
        if (oldA != newA || before != after || oldC != newC)
            changed = 1;
    }
    mask = 0;
    if ((*(char *)&g_gtmain_new_total_record_flag)) {
        second->value = g_gtmain_best_total_record_ms;
        mask = 2;
        second->value2 = g_gtmain_race_entries[0].id;
    }
    if ((*(char *)&g_gtmain_new_best_lap_flag)) {
        first->value = g_gtmain_best_lap_record_ms;
        mask |= 1;
        first->value2 = g_gtmain_race_entries[0].id;
    }
    lap_times = (char *)g_gtmain_lap_times_ms;
    mode = g_gtmain_player_finish_rank;
    setting = (*(short *)&g_gtmain_race_lap_limit);
    total = *value;
    show_arcade_race_result(mask, mode, first, second, lap_times, setting, total, changed);
    mask = 0;
    if (after != 0)
        mask = before != after;
    if (mask != 0) {
        next_exe = (int)"gtend.exe";
    }
    return mask;
}
