#include "track_node.h"

extern int g_gtmain_track_nodes_ptr;

struct SurfaceQuery {
    union {
        unsigned int word;
        unsigned char bytes[4];
    } surface;
    unsigned short sector;
    int pos[3];
    int height;
};

unsigned int *find_surface_polygon(struct TrackNode *, int *);
int interpolate_surface_height(struct TrackNode *, unsigned int *, int *);

void query_course_surface(struct SurfaceQuery *query)
{
    struct TrackNode *first, *node;
    unsigned int *poly;
    unsigned int flags;

    query->sector = update_course_sector(query->sector, query->pos);
    first = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[query->sector];
    node = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->nodes[query->sector];
    if (!(poly = find_surface_polygon(node, query->pos)) &&
        !(poly = find_surface_polygon(node = node->next, query->pos)) &&
        !(poly = find_surface_polygon(node = first->prev, query->pos))) {
        query->surface.word = 0;
        query->surface.bytes[0] = 7;
        query->surface.bytes[1] = 4;
        query->height = 0x7fffffff;
    } else {
        flags = poly[1];
        query->surface.word = 0;
        query->surface.bytes[0] = flags >> 28;
        query->surface.bytes[1] = (flags >> 23) & 3;
        query->surface.bytes[2] = (flags >> 25) & 3;
        query->height = interpolate_surface_height(node, poly, query->pos);
    }
}
