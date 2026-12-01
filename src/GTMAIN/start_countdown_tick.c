#if defined(VERSION_US)
#define start_countdown_frames g_gtmain_us_countdown_frames
#define start_countdown_seconds g_gtmain_us_countdown_secs
#define g_gtmain_race_bgm_track_id g_gtmain_us_race_bgm_track
#elif defined(VERSION_EU)
#define start_countdown_frames g_gtmain_eu_countdown_frames
#define start_countdown_seconds g_gtmain_eu_countdown_secs
#define g_gtmain_race_bgm_track_id g_gtmain_eu_race_bgm_track
#endif

extern short start_countdown_frames;
extern short start_countdown_seconds;
extern char g_gtmain_race_bgm_track_id;
extern int frame_rate;
void play_xa_track(int, int);
void play_race_sfx(int);

void tick_start_countdown(void)
{
    short frames = start_countdown_frames;
    if (frames != 0) {
        int seconds, previous, sound;

        frames--;
        seconds = frames / frame_rate;
        previous = start_countdown_seconds;
        start_countdown_frames = frames;
        start_countdown_seconds = seconds;
        if (previous != seconds && seconds < 4) {
            sound = 8;
            if (seconds == 0) {
                play_xa_track(g_gtmain_race_bgm_track_id, 1);
                sound = 10;
            }
            play_race_sfx(sound);
        }
    }
}
