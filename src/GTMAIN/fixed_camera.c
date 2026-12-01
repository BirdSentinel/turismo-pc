/* Course camera: place the camera at the position, rotation and projection the current event fixes. */

#include "race_camera.h"
#include "vector_math.h"

typedef struct FixedCameraEvent {
    CameraEvent event;
    int fov;
    Vec3i pos;
    SVECTOR rot;
} FixedCameraEvent;

int camera_set_projection();
int update_course_sector();

void camera_place_fixed(RaceCamera *cam)
{
    FixedCameraEvent *event;

    event = (FixedCameraEvent *)camera_event;
    camera_set_projection(cam, event->fov);
    cam->pos = event->pos;
    rotation_from_yxz(cam->mat.m[0], event->rot.vy, event->rot.vx, event->rot.vz);
    cam->track_pos = update_course_sector(event->event.sector, &cam->pos);
}
