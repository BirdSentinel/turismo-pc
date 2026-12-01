/* Course camera: move along the event's path, aim at the car and set the projection
   distance from the car's distance so the car keeps its size on screen. */

#include "race_camera.h"
#include "vector_math.h"

typedef struct ZoomCameraEvent {
    CameraEvent event;
    unsigned short dist_max;
    unsigned short dist_min;
    unsigned short scale;
    unsigned char before_path_padding[6];
    CameraPath path;
} ZoomCameraEvent;

struct CarSize {
    unsigned char lead_padding[0x4c];
    short shift;
    short size;
};

struct CarSlotData {
    unsigned char lead_padding[0x44];
    struct CarSize *size;
};

int camera_distance(VECTOR *dir);
int camera_set_projection(int, int);
int update_course_sector(int, int *);

int camera_place_zoom(RaceCamera *cam)
{
    CarSlot *car;
    ZoomCameraEvent *event;
    struct CarSize *size;
    int *cam_pos;
    VECTOR dir;
    int shift;
    int dist;
    int dist_max;
    int dist_min;

    cam_pos = &cam->pos.x;
    car = cam->car;
    event = (ZoomCameraEvent *)camera_event;
    size = car->data->size;
    camera_sample_path((Vec3i *)cam_pos, &event->path);
    cam->track_pos = update_course_sector(event->event.sector, cam_pos);
    dir.vx = car->world_pos[0] - cam->pos.x;
    dir.vy = car->world_pos[1] - cam->pos.y;
    dir.vz = car->world_pos[2] - cam->pos.z;
    dir.vy += 0xcccc;
    rotation_from_direction(&cam->mat, &dir.vx);
    dist = camera_distance(&dir);
    shift = size->shift - 16;
    dist *= 10496;
    if (shift >= 0) {
        dist >>= shift;
    } else {
        dist <<= -shift;
    }
    dist /= size->size;
    dist *= event->scale;
    dist >>= 12;
    dist_max = event->dist_max;
    dist_min = event->dist_min;
    if (dist > dist_max) {
        dist = dist_max;
    } else if (dist < dist_min) {
        dist = dist_min;
    }
    return camera_set_projection((int)cam, dist);
}
