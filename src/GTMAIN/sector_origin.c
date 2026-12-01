/* A course sector's origin. */
#include "track_node.h"

extern int g_gtmain_track_nodes_ptr;

static void course_sector_origin(int sector, int *origin)
{
    struct NodeOrigin { int xyz[3]; };

    *(struct NodeOrigin *)origin = *(struct NodeOrigin *)((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector]->origin;
}
