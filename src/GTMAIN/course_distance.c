/* Distance along the lap of pos: its sector's distance plus the fraction of the way to the next. */
#include "track_node.h"

extern int g_gtmain_track_nodes_ptr;

int dot_long_short(int *, short *);

int course_distance(int sector, int *pos)
{
    int relative[3];
    struct TrackNode *node, *next;
    int from, to, total, fraction;
    int distance, length, result;

    sector = update_course_sector(sector, pos);
    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[sector];
    next = node->next;
    relative[0] = pos[0] - node->origin[0];
    relative[1] = pos[1] - node->origin[1];
    relative[2] = pos[2] - node->origin[2];
    from = dot_long_short(relative, node->normal);
    from = ((long long)from * node->scale_here) >> 12;
    relative[0] = next->origin[0] - pos[0];
    relative[1] = next->origin[1] - pos[1];
    relative[2] = next->origin[2] - pos[2];
    to = dot_long_short(relative, next->normal);
    to = ((long long)to * node->scale_next) >> 12;
    total = to + from;
    if (total != 0)
        fraction = ((long long)from * 4096) / total;
    else
        fraction = 0;
    distance = node->distance;
    length = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->length;
    result = next->distance - distance;
    if (result > length)
        result -= length;
    else if (result < 0)
        result += length;
    result = ((long long)result * fraction) >> 12;
    result += distance;
    if (result > length)
        result -= length;
    else if (result < 0)
        result += length;
    return result;
}
