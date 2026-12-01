#include "course_data.h"
#include "track_node.h"
#include "race_camera.h"

struct CameraEventList {
    unsigned short count;
    unsigned short mod;
    CameraEvent *items[1];
};
extern struct TrackNodes *g_gtmain_track_nodes_ptr;

CameraEvent *camera_event_find(int lap, int course_dist)
{
    struct CameraEventList *list = g_gtmain_course_data_ptr->camera_events;
    int total = g_gtmain_track_nodes_ptr->length;
    int mod = list->mod;
    int count = list->count;
    int i;
    if (mod != 0 && lap > mod) {
        lap = ((lap - 1) % mod) + 1;
    }
    for (i = 0; i < count; i++) {
        CameraEvent *e = list->items[i];
        int lmin = e->lap_min;
        int lmax = e->lap_max;
        if (lap >= lmin && lap <= lmax) {
            int start = e->start;
            int end = e->end;
            int pos = course_dist;
            if (end < start) {
                end += total;
            }
            if (lap > lmin) {
                pos += total;
            }
            if (pos >= start && pos < end) {
                return e;
            }
        }
    }
    return 0;
}
