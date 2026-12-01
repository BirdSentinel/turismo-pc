/* Course sector tracking: from a sector, step back or forward to the one whose span holds pos. */
#include "track_node.h"

extern int g_gtmain_track_nodes_ptr;

int dot_long_short(int *, short *);

int update_course_sector(int sector, int *pos)
{
    struct TrackNode *node, *next;
    int delta[3];
    int next_sector;

    next = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    for (;;) {
        node = next;
        delta[0] = pos[0] - node->origin[0];
        delta[1] = pos[1] - node->origin[1];
        delta[2] = pos[2] - node->origin[2];
        if (dot_long_short(delta, node->normal) >= 0)
            break;
        next = node->prev;
        if (!next)
            return sector;
        sector = node->prev_index;
    }
    for (;;) {
        next = node->next;
        if (!next)
            return sector;
        next_sector = node->next_index;
        node = next;
        delta[0] = pos[0] - node->origin[0];
        delta[1] = pos[1] - node->origin[1];
        delta[2] = pos[2] - node->origin[2];
        if (dot_long_short(delta, node->normal) < 0)
            return sector;
        sector = next_sector;
    }
}
