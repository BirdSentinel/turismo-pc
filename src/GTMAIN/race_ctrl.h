#ifndef RACE_CTRL_H
#define RACE_CTRL_H

#include "car_physics.h"

/* License test progress and result. */
#define RACE_CTRL_RESET 0
#define RACE_CTRL_RUNNING 1
#define RACE_CTRL_FINISHED 2
#define RACE_CTRL_ABORTED 3

typedef struct {
    unsigned short mode;
    unsigned short state;
    int target;         /* mode 1: course position the rear wheels must pass; modes 3, 4: lap */
    int limit;          /* mode 1: course position the front wheels must not pass */
    unsigned int time;  /* result time, compared with the medal times */
} RaceCtrl;

extern RaceCtrl g_gtmain_race_ctrl_state;

int race_ctrl_init(int mode, CarPhys *car, int target, int limit);
void race_ctrl_record_split_time(unsigned int time);
void race_ctrl_record_lap_time(unsigned int time);
void race_ctrl_record_target_time(int lap, int time);

#endif
