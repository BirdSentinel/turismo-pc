/* The race loop's done test: the race's exit request, or 3 once a replay's
 * input stream has run out. */
#include "car_physics.h"
#include "input_stream.h"

extern int replay_mode;
extern int g_gtmain_session_exit_code;
extern char g_gtmain_car_slots[];
extern unsigned char g_gtmain_active_event_kind;

int race_is_done(void)
{
    int done;

    if (replay_mode != 1 || (g_gtmain_active_event_kind != 2 || input_stream_ended(((CarSlot *)g_gtmain_car_slots)[1].input) == 0) && input_stream_ended(((CarSlot *)g_gtmain_car_slots)[0].input) == 0) {
        done = *(char *)&g_gtmain_session_exit_code;
    } else {
        done = 3;
    }
    return done;
}
