/* Zeroes the stored replay's car count unless it was recorded in the session's mode, on the
   current course and over the same lap limit, and never in high frame-rate mode. */

/* A replay header in the session settings, laid out as the one init_replay_header fills. */
struct GhostReplayHead {
    char before_course_padding[0x194];
    unsigned short course;
    char before_mode_padding[0x330 - 0x196];
    unsigned short mode;        /* the session's mode and sub-mode bytes */
    char before_car_count_padding[4];
    unsigned char car_count;
    unsigned char lap_limit;
};

extern char g_gtmain_session_settings[];
extern unsigned char current_course;
extern int g_gtmain_race_lap_limit;
extern int frame_rate_mode;

#if defined(VERSION_US) || defined(VERSION_EU)
#define GHOST_REPLAY_HEAD_OFFSET 0x2440
#else
#define GHOST_REPLAY_HEAD_OFFSET 0x243C
#endif

void validate_ghost_replay(void)
{
    struct GhostReplayHead *head = (struct GhostReplayHead *)(g_gtmain_session_settings + GHOST_REPLAY_HEAD_OFFSET);
    if (*(unsigned short *)g_gtmain_session_settings != head->mode || current_course != head->course || *(short *)&g_gtmain_race_lap_limit != head->lap_limit || frame_rate_mode == 1) {
        head->car_count = 0;
    }
}
