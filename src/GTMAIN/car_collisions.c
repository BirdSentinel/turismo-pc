/* The race step's collision pass: each car advances by its step delta and
 * slides along any wall it hits, then the car-to-car passes run. */
#include "car_physics.h"

void car_scale_step_delta();

#include "gt_phys_math.h"

/* Scratchpad: each car's step delta {x, z, height, yaw}. */
#define SCRATCH_STEP_DELTA ((int (*)[4])0x1f8000b4)

#if defined(VERSION_US)
#define start_countdown_seconds g_gtmain_us_countdown_secs
#elif defined(VERSION_EU)
#define start_countdown_seconds g_gtmain_eu_countdown_secs
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern short start_countdown_seconds;
#else
int car_at_line_endpoint(CarPhys *car);
#endif
void car_update_corners(int);
int car_probe_wall_hits(CarPhys *car, int *out_t, int *out_idx);

int car_advance_check_wall(CarPhys *car, int *delta, int *out_remaining, int mode)
{
    int frac;
    int hit_edge;
    int hit;
    short yaw;

#if defined(VERSION_US) || defined(VERSION_EU)
    hit = 0;
#endif
    car->pos[0] += delta[0];
    car->pos[1] += delta[1];
    car->pos[2] += delta[2];
    yaw = car->yaw + delta[3];
    hit_edge = 0;
    car->yaw = yaw;
    if (yaw >= 0x1000) {
        car->yaw = yaw - 0x1000;
    }
    if (car->yaw < -4095) {
        car->yaw += 0x1000;
    }

    if (mode != ADVANCE_SLIDE) {
        car->edge_side = 1 - car->edge_side;
    }

    car_update_corners((int)car);

#if defined(VERSION_US) || defined(VERSION_EU)
    if (car->state != 4 && start_countdown_seconds == 0) {
        hit = car_probe_wall_hits(car, &frac, &hit_edge);
    }
#else
    if (car->state != 4 && car_at_line_endpoint(car) == 0) {
        hit = car_probe_wall_hits(car, &frac, &hit_edge);
    } else {
        hit = 0;
    }
#endif

    if (hit == 0) {
        *out_remaining = 0;
        return 0;
    }

    car->hit_edge = hit_edge;
    switch (mode) {
    case ADVANCE_SLIDE:
    case ADVANCE_PUSH:
        car_wall_hit_response(car);
        break;
    case ADVANCE_STEP:
        car->hit_response = 0;
        car_wall_hit_response(car);
        break;
    }

    frac = 0x1000 - frac;
    *out_remaining = frac;

    car->pos[0] -= FMUL(delta[0], frac);
    car->pos[1] -= FMUL(delta[1], frac);
    car->pos[2] -= FMUL(delta[2], frac);
    car->yaw -= (delta[3] * frac) / 4096;
    if (car->yaw >= 0x1000) {
        car->yaw -= 0x1000;
    }
    if (car->yaw < -4095) {
        car->yaw += 0x1000;
    }

    car->pos[0] -= car->hit_nx >> 4;
    car->pos[1] += car->hit_nz >> 4;

    if (mode != ADVANCE_STEP) {
        car_update_corners((int)car);
    }
    return hit;
}

void car_slide_along_wall(CarPhys *car, int *delta, int remaining, int mode)
{
    int vx;
    int vz;
    int tx;
    int tz;
    int speed;
    int ax;
    int az;
    int lesser;
    int lost_x;
    int lost_z;
    int lost_lesser;
    int rem;
    int lost_sum;

    vx = car->vel[0];
    tx = car->hit_nz;
    vz = car->vel[1];
    tz = car->hit_nx;
    speed = FMUL(vx, tx) + FMUL(vz, tz);
    car->vel[0] = FMUL(speed, tx);
    car->vel[1] = FMUL(speed, tz);
    if (car->vel[2] > 0x1000) {
        ax = -vx;
        az = -vz;
        if (ax < 0) ax = -ax;
        lesser = ax;
        if (az < 0) az = -az;
        if (az < lesser) lesser = az;
        ax += az;
        ax -= lesser >> 1;
        if (ax > 0) {
            car->vel[2] = FMUL(car->vel[2], (int)(((long long)speed << 12) / ax));
        }
    }
    if (mode != ADVANCE_SLIDE) {
        lost_x = vx - car->vel[0];
        lost_z = vz - car->vel[1];
        if (lost_x < 0) lost_x = -lost_x;
        if (lost_z < 0) lost_z = -lost_z;
        lost_lesser = lost_x;
        if (lost_z < lost_lesser) lost_lesser = lost_z;
        lost_sum = lost_x + lost_z;
        /* kept: without both barriers sched1 hoists the shift above the sum and lost_lesser takes speed's register. */
        __asm__ volatile ("");
        lost_lesser >>= 1;
        speed = lost_sum - lost_lesser;
        __asm__ ("" :: "r"(lost_lesser));
        car->impact = speed * 41 / 4096;
        SCRATCH_STEP_TIME = car->dt;
        car_scale_step_delta(car, delta, remaining);
        car_advance_check_wall(car, delta, &rem, ADVANCE_SLIDE);
    }
}

static void car_update_wall_collision(CarPhys *car, int *delta)
{
    int remaining;
    unsigned char hit;

    hit = car_advance_check_wall(car, delta, &remaining, ADVANCE_STEP);
    car->track_hit = hit;
    if (hit == 0) {
        car->impact = 0;
    } else {
        car->collision_flags |= 1;
        car_slide_along_wall(car, delta, remaining, ADVANCE_STEP);
    }
}

extern int frame_rate;

void car_collision_project_corners();
void car_collision_detect_pairs();
void car_collision_reproject_hits();
void car_collision_separate();
void car_clear_proximity();
int car_update_proximity();

void update_car_collisions(CarSlot *entries, int count)
{
    int i;
    int j;
    CarPhys *car;

    for (i = 0; i < count; i++) {
        car_clear_proximity(&entries[i].phys);
    }
    for (i = 0; i < count; i++) {
        car_update_wall_collision(&entries[i].phys, SCRATCH_STEP_DELTA[i]);
    }
    car_collision_project_corners(entries, count);
    car_collision_detect_pairs(entries, count);
    car_collision_resolve(entries, count);
    car_collision_reproject_hits(entries, count);
    car_collision_separate(entries, count);
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            car_update_proximity(&entries[i].phys, &entries[j].phys);
        }
    }
    for (i = 0; i < count; i++) {
        car = &entries[i].phys;
        if (car->impact != 0) {
            if (car->impact > 0x1000) {
                car->impact = 0x1000;
            }
            if (car->timer_22 < frame_rate * 3 / 5) {
                car->timer_22 = frame_rate;
            }
        }
    }
}
