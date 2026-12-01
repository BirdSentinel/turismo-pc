#ifndef TOTAL_TIME_H
#define TOTAL_TIME_H

extern int total_time_ms;

void reset_total_time(void);
void set_total_time(int time_ms);
void draw_total_time(int ot, int x, int y);

#endif
