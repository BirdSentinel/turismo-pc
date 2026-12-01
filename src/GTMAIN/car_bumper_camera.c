/* Whether the active race camera is riding in the given car. */
#include "race_camera.h"

extern int g_gtmain_active_camera_ptr;

int car_is_bumper_camera(CarSlot *car)
{
    RaceCamera *cam;
    int in_car;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    if (car == cam->car) {
        in_car = cam->in_car;
    } else {
        in_car = 0;
    }
    return in_car;
}
