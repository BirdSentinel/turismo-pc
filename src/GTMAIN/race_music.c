#include "sound_driver.h"

extern int replay_mode;
extern int g_gtmain_xa_play_loop_flag;
extern char g_gtmain_race_bgm_track_id;
extern int g_gtmain_active_xa_track_id;
extern char g_gtmain_xa_music_playing;
extern int g_gtmain_active_event_kind;
extern char g_gtmain_race_bgm_shuffle_bag[];
void load_car_banks(void);
unsigned char shuffle_next();

void init_race_music(void)
{
    int val;

    load_car_banks();
    val = -1;
    switch (*(unsigned char *)&g_gtmain_active_event_kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        val = 10;
        break;
    case 5:
        val = 11;
        break;
    }
    *(char *)&g_gtmain_active_xa_track_id = val;
    *(char *)&g_gtmain_xa_play_loop_flag = 0;
    g_gtmain_race_bgm_track_id = shuffle_next(replay_mode == 1 ? g_gtmain_race_bgm_shuffle_bag + 16 : g_gtmain_race_bgm_shuffle_bag);
    g_gtmain_xa_music_playing = 0;
    spu_set_reverb_volume(0x1999, 0x1999);
}
