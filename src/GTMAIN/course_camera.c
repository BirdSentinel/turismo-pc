/* Course camera: find the camera event the followed car is in and place the camera by its type. */

#include "race_camera.h"
#include "track_node.h"

extern struct TrackNodes *g_gtmain_track_nodes_ptr;
void camera_cycle_car(RaceCamera *cam, int buttons);
int camera_place_path();
void camera_place_fixed();
void camera_place_preset();
int camera_place_zoom();
void camera_update_car(char *);
CameraEvent *camera_event_find(int lap, int course_dist);

void camera_update_course(RaceCamera *cam)
{
    unsigned short pressed;
    CarSlot *car;
    int lap;
    CameraEvent *event;
    int dist;
    int end;
    int start;
    int course_len;
    int type;

    pressed = cam->pad->raw.trig;
    car = cam->car;
    camera_cycle_car(cam, pressed);
    lap = car->phys.lap;
    event = camera_event_find(lap, car->phys.course_dist);
    if (event == 0) {
        camera_update_car((char *)cam);
    } else {
        dist = car->phys.course_dist;
        end = event->end;
        start = event->start;
        course_len = g_gtmain_track_nodes_ptr->length;
        if (end < start) {
            end += course_len;
        }
        if (dist < start) {
            dist += course_len;
        }
        end -= start;
        dist -= start;
        if (end != 0) {
            g_gtmain_camera_event_frac_q12 = ((long long)dist * 0x1000) / end;
        } else {
            g_gtmain_camera_event_frac_q12 = 0;
        }
        type = event->type;
        camera_event = event;
        switch (type) {
        case CAMERA_EVENT_PATH:
            camera_place_path(cam);
            break;
        case CAMERA_EVENT_FIXED:
            camera_place_fixed(cam);
            break;
        case CAMERA_EVENT_PRESET:
            camera_place_preset(cam);
            break;
        case CAMERA_EVENT_ZOOM:
            camera_place_zoom(cam);
            break;
        }
    }
}
