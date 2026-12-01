/* A course sector's plane normal, as x, z and y. */
#include "track_node.h"

extern int g_gtmain_track_nodes_ptr;

static void course_sector_normal(int sector, int *x, int *z, int *y)
{
    struct TrackNode *node;

    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    *x = node->normal[0];
    *z = node->normal[2];
    *y = node->normal[1];
}
