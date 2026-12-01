/* Evaluate a linear camera path. */

#include "camera_path.h"

int vec3_lerp_q12(int *dst, int *a, int *b, int t);

void camera_path_linear(LinePath *path, Vec3i *out)
{
    int i;
    int total = 0;
    int count = path->path.count;
    int rem;
    int t;

    for (i = 0; i < count; i++) {
        total += path->segs[i].weight;
    }
    if (total == 0 || count < 2) {
        *out = path->segs[0].pos;
        return;
    }
    rem = (int)(((long long)total * g_gtmain_camera_event_frac_q12) >> 12);
    for (i = 0; i < count - 1; i++) {
        total = path->segs[i + 1].weight;
        if (rem < total) {
            break;
        }
        rem -= total;
    }
    if (total != 0) {
        t = ((long long)rem * 4096) / total;
    } else {
        t = 0;
    }
    if (t < 0) {
        t = 0;
    } else if (t >= 4096) {
        t = 4096;
    }
    vec3_lerp_q12(&out->x, &path->segs[i].pos.x, &path->segs[i + 1].pos.x, t);
}
