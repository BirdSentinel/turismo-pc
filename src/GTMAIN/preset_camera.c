/* Course camera: place the camera at one of the car-relative presets the current event names. */

#include "race_camera.h"

typedef struct PresetCameraEvent {
    CameraEvent event;
    unsigned short preset;
    unsigned short dist;
} PresetCameraEvent;

void camera_place_car_angle(char *cam, int mode, int fov);

void camera_place_preset(RaceCamera *cam)
{
    PresetCameraEvent *event;

    event = (PresetCameraEvent *)camera_event;
    camera_place_car_angle((char *)cam, event->preset, event->dist);
}
