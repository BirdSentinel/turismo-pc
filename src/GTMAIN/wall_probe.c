#include "track_node.h"

extern int g_gtmain_track_nodes_ptr;

/* hit_t: crossing point along from..to in 1/4096; 4096 is no crossing */
struct WallProbe {
    int from[3];
    int to[3];
    int hit_t;
    char hit_result_tail[0x2c - 0x1c];
};

void intersect_course_walls();

void probe_track_walls(int index, struct WallProbe *probes)
{
    struct TrackNode *node;

    probes[0].hit_t = 4096;
    probes[1].hit_t = 4096;
    probes[2].hit_t = 4096;
    probes[3].hit_t = 4096;
    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[index];
    intersect_course_walls(probes, node);
    intersect_course_walls(probes, node->next);
    intersect_course_walls(probes, node->prev);
}
