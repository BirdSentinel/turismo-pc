/* Course sector search: the sector whose center is nearest pos, refined by update_course_sector. */
#include "track_node.h"

extern int g_gtmain_track_nodes_ptr;

int find_course_sector(int *pos)
{
    struct TrackNode *node;
    int best, min, i, dx, dy, dz, d, count;

    best = -1;
    min = 0x7fffffff;
    count = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->count;
    for (i = 0; i < count; i++) {
        node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[i];
        dx = (node->center[0] - pos[0]) >> 16;
        dy = (node->center[1] - pos[1]) >> 16;
        dz = (node->center[2] - pos[2]) >> 16;
        d = dx * dx + dy * dy + dz * dz;
        if (d < min) {
            min = d;
            best = i;
        }
    }
    if (best == -1)
        return best;
    return update_course_sector(best, pos);
}
