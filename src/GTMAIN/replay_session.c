#include "total_time.h"
#include "lap_times.h"
#include "course_indices.h"

typedef struct {
    short words[97];
} ReplayHeaderCopyBlock;

typedef struct {
    int f000;
    char f004[400];
    unsigned char f194;
    unsigned char after_course_padding;
    char f196[10];
    unsigned short primary_player_car_id;
    unsigned short secondary_player_car_id;
    char player_car_records[96];
    char f204[96];
    ReplayHeaderCopyBlock copy_src;
    char before_frame_rate_padding[9];
    unsigned char f32f;
    unsigned char f330;
    unsigned char f331;
    unsigned char f332;
    unsigned char before_slot_meta_padding;
    unsigned char f334;
    unsigned char f335;
    unsigned char f336;
    unsigned char f337;
} ReplaySessionHeader;

extern int replay_mode;
extern int frame_rate_mode;
extern int g_gtmain_race_lap_limit;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern unsigned char g_gtmain_course_ranking_idx;
extern short g_gtmain_player_car_ids[];
extern signed char g_gtmain_player_car_slot_meta[];
extern char g_gtmain_ai_car_packed_ids[];
extern char g_gtmain_player_car_records[];
extern char g_gtmain_p2_car_record[];
extern char g_gtmain_session_settings[];
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
extern char g_gtmain_replay_primary_buf[];
extern char g_gtmain_car_param_db_buf[];

void init_race_car_specs(char *, int, int, int);
void set_speed_test_title(int);
void license_set_title(void);
int run_race_loop(void);
void set_race_result_headings(int);
void load_race_sfx_bank(int);
void *crt_memcpy(void *, void *, int);

int run_replay_session(void)
{
    ReplaySessionHeader *r = (ReplaySessionHeader *)g_gtmain_replay_primary_buf;

    total_time_ms = r->f000;
    crt_memcpy(g_gtmain_lap_times_ms, r->f004, 400);
    current_course = ((ReplaySessionHeader *)g_gtmain_replay_primary_buf)->f194;
    crt_memcpy(g_gtmain_ai_car_packed_ids, r->f196, 10);
    g_gtmain_player_car_ids[0] = ((ReplaySessionHeader *)g_gtmain_replay_primary_buf)->primary_player_car_id;
    g_gtmain_player_car_ids[1] = ((ReplaySessionHeader *)g_gtmain_replay_primary_buf)->secondary_player_car_id;
    crt_memcpy(g_gtmain_player_car_records, r->player_car_records, 96);
    crt_memcpy(g_gtmain_p2_car_record, r->f204, 96);
#if defined(VERSION_US) || defined(VERSION_EU)
    *(ReplayHeaderCopyBlock *)((char *)r - 232) = r->copy_src;
#else
    *(ReplayHeaderCopyBlock *)((char *)r - 228) = r->copy_src;
#endif
    frame_rate_mode = r->f32f;
    g_gtmain_active_event_kind = r->f331;
    *(unsigned char *)g_gtmain_session_settings = r->f330;
    *(unsigned char *)&g_gtmain_active_stage_phase = r->f332;
    g_gtmain_player_car_slot_meta[0] = r->f334;
    g_gtmain_player_car_slot_meta[3] = 1;
    g_gtmain_configured_car_count = r->f336;
    *(short *)&g_gtmain_race_lap_limit = r->f337;
    load_race_sfx_bank(g_gtmain_active_event_kind == 4);
    set_race_result_headings(0);
    if (*(unsigned char *)g_gtmain_session_settings == 1) {
        g_gtmain_course_ranking_idx = arcade_course_ranking_index(current_course);
    }
    switch (g_gtmain_active_event_kind) {
    case 4:
        license_set_title();
        break;
    case 5:
        set_speed_test_title(*(unsigned char *)&g_gtmain_active_stage_phase);
        break;
    }
    init_race_car_specs(g_gtmain_car_param_db_buf, 3, g_gtmain_active_event_kind, r->f335);
    replay_mode = 1;
    return run_race_loop();
}
