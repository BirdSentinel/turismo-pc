/* Sweeps the car's four body corners from their previous to their current
 * place against the course walls and reports the earliest hit. */
#include "car_physics.h"

/* A wall probe as probe_track_walls takes it: a segment from..to in
 * 1/16 units; hit_t is where it first crosses a wall, in 1/4096 of the
 * segment, 4096 for no crossing. */
typedef struct {
    int from[3];
    int to[3];
    short hit_t;
    short pad1a;
    short hit_nz;
    short hit_nx;
    char after_hit_normal_padding[12];
} WallProbe;

#define SCRATCH_WALL_PROBES ((WallProbe *)0x1f800004)

void probe_track_walls(int, WallProbe *);

int car_probe_wall_hits(CarPhys *car, int *out_t, int *out_idx)
{
    int cur = car->edge_side;
    int prev = 1 - cur;
    unsigned int i;
    int mask;
    short min_t;
    int best_idx;
    int bit;

    for (i = 0; i < 4; i++) {
        SCRATCH_WALL_PROBES[i].from[0] = car->edge[prev][i].x << 4;
        SCRATCH_WALL_PROBES[i].from[1] = car->edge[prev][i].z << 4;
        SCRATCH_WALL_PROBES[i].from[2] = 0;
        SCRATCH_WALL_PROBES[i].to[0] = car->edge[cur][i].x << 4;
        SCRATCH_WALL_PROBES[i].to[1] = car->edge[cur][i].z << 4;
        SCRATCH_WALL_PROBES[i].to[2] = 0;
    }
    probe_track_walls(car->course_sector, SCRATCH_WALL_PROBES);
    mask = 0;
    min_t = 4096;
    best_idx = 0;
    bit = 1;
    for (i = 0; i < 4; i++) {
        short t = SCRATCH_WALL_PROBES[i].hit_t;
        if (t != 4096) {
            mask |= bit;
            if (t < min_t) {
                best_idx = i;
                min_t = t;
            }
        }
        bit <<= 1;
    }
    *out_idx = best_idx;
    *out_t = min_t;
    if (mask == 0) {
        return 0;
    }
    car->hit_nz = SCRATCH_WALL_PROBES[best_idx].hit_nz;
    car->hit_nx = SCRATCH_WALL_PROBES[best_idx].hit_nx;
    return mask;
}
