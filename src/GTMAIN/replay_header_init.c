typedef struct {
    unsigned char id;
    unsigned char colour;
    short w[96];
} CarData;

typedef struct {
    char c[9];
} ReplayModeTag;

typedef struct {
    int flag;
    char data[400];
    short ver;
    char name[10];
    short s0;
    short s1;
    char text0[96];
    char text1[96];
    CarData car;
    ReplayModeTag tag;
    unsigned char b815;
    unsigned char mode;
    unsigned char sub;
    unsigned char opt;
    unsigned char carid;
    unsigned char b820;
    unsigned char b821;
    unsigned char b822;
    unsigned char b823;
} SaveHead;

typedef struct {
    unsigned char mode;
    unsigned char sub;
    unsigned char opt;
    unsigned char pad;
    CarData car;
#if defined(VERSION_US) || defined(VERSION_EU)
    char before_save_padding[38];
#else
    char before_save_padding[34];
#endif
    SaveHead save;
} GameState;

extern int replay_mode;
extern int frame_rate_mode;
extern short g_gtmain_race_lap_limit;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern short g_gtmain_player_car_ids[];
extern short g_gtmain_p2_car_id;
extern signed char g_gtmain_player_car_slot_meta[];
extern char g_gtmain_ai_car_packed_ids[];
extern char g_gtmain_player_car_records[];
extern char g_gtmain_p2_car_record[];
extern ReplayModeTag g_gtmain_arcade_replay_tag;
extern ReplayModeTag g_gtmain_sim_replay_tag;
extern char g_gtmain_session_settings[];
extern char g_gtmain_replay_primary_buf[];

int crt_memset();
int crt_memcpy();

void init_replay_header(void)
{
    SaveHead *p;

    if (replay_mode == 0) {
        *(int *)g_gtmain_replay_primary_buf = 0;
        p = &((GameState *)g_gtmain_session_settings)->save;
        crt_memset(p->data, 0, 400);
        p->ver = current_course;
        crt_memcpy(p->name, g_gtmain_ai_car_packed_ids, 10);
        p->s0 = g_gtmain_player_car_ids[0];
        p->s1 = g_gtmain_p2_car_id;
        crt_memcpy(p->text0, g_gtmain_player_car_records, 96);
        crt_memcpy(p->text1, g_gtmain_p2_car_record, 96);
        p->car = ((GameState *)g_gtmain_session_settings)->car;
        if (((GameState *)g_gtmain_session_settings)->mode == 1) {
            p->tag = g_gtmain_arcade_replay_tag;
        } else {
            p->tag = g_gtmain_sim_replay_tag;
        }
        p->b815 = *(unsigned char *)&frame_rate_mode;
        p->mode = ((GameState *)g_gtmain_session_settings)->mode;
        p->sub = ((GameState *)g_gtmain_session_settings)->sub;
        p->opt = ((GameState *)g_gtmain_session_settings)->opt;
        p->carid = ((GameState *)g_gtmain_session_settings)->car.colour;
        p->b820 = g_gtmain_player_car_slot_meta[0];
        p->b822 = g_gtmain_configured_car_count;
        p->b823 = *(unsigned char *)&g_gtmain_race_lap_limit;
    }
}
