/* The live lap time, when present, occupies the slot after the appended times. */
#ifndef LAP_TIMES_H
#define LAP_TIMES_H

enum { LAP_TIME_CAPACITY = 100 };

extern short g_gtmain_session_max_speed;
extern signed char g_gtmain_recorded_lap_count;
extern int g_gtmain_lap_times_ms[LAP_TIME_CAPACITY];

void reset_lap_times(void);
void add_lap_time(int time_ms);
void set_current_lap_time(int time_ms);

#endif
