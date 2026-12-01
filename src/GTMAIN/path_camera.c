/* Course camera: move along the event's path, aim at the car and blend the projection distance. */

#include "race_camera.h"
#include "vector_math.h"

typedef struct PathCameraEvent {
    CameraEvent event;
    unsigned short dist_start;
    unsigned short dist_end;
    unsigned char before_path_padding[4];
    CameraPath path;
} PathCameraEvent;

int camera_set_projection(int, int);
int update_course_sector(int, int *);

int camera_place_path(RaceCamera *cam)
{
    int *pos;
    PathCameraEvent *event;
    CarSlot *car;
    VECTOR dir;
    int dist_start;
    int dist;

    pos = &cam->pos.x;
    event = (PathCameraEvent *)camera_event;
    car = cam->car;
    camera_sample_path((Vec3i *)pos, &event->path);
    cam->track_pos = update_course_sector(event->event.sector, pos);
    dir.vx = car->world_pos[0] - cam->pos.x;
    dir.vy = car->world_pos[1] - cam->pos.y;
    dir.vz = car->world_pos[2] - cam->pos.z;
    dir.vy += 0xcccc;
    rotation_from_direction(&cam->mat, &dir.vx);
    dist_start = event->dist_start;
    dist = event->dist_end - dist_start;
    dist *= g_gtmain_camera_event_frac_q12;
    dist >>= 12;
    dist += dist_start;
    return camera_set_projection((int)cam, dist);
}
