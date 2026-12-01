/* Course and race settings for each stage of a championship round. */
#include "championship_stage.h"
#include "course_indices.h"

extern int g_gtmain_is_single_race_flag;
extern signed char g_gtmain_pit_menu_stage_flag;
extern short g_gtmain_race_lap_limit;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern int g_gtmain_active_stage_phase;
extern unsigned char g_gtmain_active_series_or_license_class;
extern unsigned char g_gtmain_active_round_or_license_test;

struct ChampionshipEvent {
    char **courses;
    int before_lap_limit_padding[4];
    unsigned short lap_limit;
};

extern char g_gtmain_champ_event_table[];

void reset_loaded_cars(void);
int find_course_by_name(char *);

int setup_championship_stage(int stage)
{
    struct ChampionshipEvent *event = &((struct ChampionshipEvent *)g_gtmain_champ_event_table)[g_gtmain_active_series_or_license_class];
    int index;

    *(unsigned char *)&g_gtmain_is_single_race_flag = event->courses[1] == 0;
    if (event->courses[g_gtmain_active_round_or_license_test] == 0)
        return 1;

    index = find_course_by_name(event->courses[g_gtmain_active_round_or_license_test]);
    if (index < 0)
        index = 0;
    else
        find_arcade_course_index(index);

    g_gtmain_pit_menu_stage_flag = 0;
    current_course = index;
    *(unsigned char *)&g_gtmain_active_stage_phase = stage;
    switch (stage) {
    case CHAMP_STAGE_QUALIFY:
        g_gtmain_configured_car_count = 1;
        g_gtmain_race_lap_limit = 1;
        break;
    case CHAMP_STAGE_FINAL:
        reset_loaded_cars();
        g_gtmain_configured_car_count = 6;
        g_gtmain_race_lap_limit = event->lap_limit;
        break;
    case CHAMP_STAGE_PIT_MENU:
        g_gtmain_pit_menu_stage_flag = 1;
        g_gtmain_configured_car_count = 1;
        g_gtmain_race_lap_limit = 0;
        break;
    }
    return 0;
}
