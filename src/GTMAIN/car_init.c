/* Sets up a car for a race: its spec, its place on the course and its race state. */
#include "car_physics.h"

static char g_gtmain_drivetrain_aid_ff[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};
static char g_gtmain_drivetrain_aid_fr_mr[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};
static char g_gtmain_drivetrain_aid_rr[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};
static char g_gtmain_drivetrain_aid_awd[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};
extern int *g_gtmain_track_nodes_ptr;

struct UnkObj_8004e7cc;

void car_set_control_mode(int, int);
void car_set_transmission_mode(CarPhys *car, int mode);
void car_build_physics_params();
void car_reset_heading(CarPhys *);
void car_reset(int);
int course_line_pit_entry(int);
int course_line_pick(unsigned int);
void car_set_line(int, int);
void car_update_time_step();

void car_init(CarPhys *car, const void *spec, int sector, int x, int z,
                   int sin, int cos, int a7, int a8, int a9, int a10)
{
    CarCfg *cfg;
    unsigned int half;
    int *course;
    int value;

    car_set_control_mode((int)car, a7);
    cfg = &car->cfg;
    car_build_physics_params(cfg, spec, car->state, 1, a10);
    car->flags_3a = 0;
    car_place(car, sector, x, z, sin, cos);
    car_reset_heading(car);
    car_reset((int)car);
    car_reset_tires(car);
    car_update_time_step(car);

    car->ai_pace_scale = a7 == 0 ? 4096 : -1;
    switch (cfg->drivetrain) {
    case 0:
        car->f6ac = g_gtmain_drivetrain_aid_ff;
        break;
    case 1:
    case 2:
        car->f6ac = g_gtmain_drivetrain_aid_fr_mr;
        break;
    case 3:
        car->f6ac = g_gtmain_drivetrain_aid_rr;
        break;
    case 4:
        car->f6ac = g_gtmain_drivetrain_aid_awd;
        break;
    }
    car_set_transmission_mode(car, a8);
    car->f7ab = a9;
    course = g_gtmain_track_nodes_ptr;
    car->lap = 0;
    half = (unsigned int)*course >> 1;
    if (car->course_dist < half)
        car->lap = 1;

    car->lap_start_time = 0;
    car->next_gap_point = 0;
    car->next_checkpoint = 0;
    car->ai_recovery_state = 0;
    car->flag_698 = 0;
    car->timer_0c = 0;
    car->finished = 0;
    car->travel = 0;
    car->f7ac = 0;
    car->timer_7ad = 0;
    car->f77c = cfg->top_speed;
    value = cfg->top_speed;
    car->idx = 0;
    car->f780 = value;
    car->f69f = course_line_pit_entry(0);
    car->rank = 1;
    car_set_line((int)car, course_line_pick(6));
}
