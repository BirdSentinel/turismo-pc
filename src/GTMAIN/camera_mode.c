#include "race_camera.h"

extern short start_countdown_seconds;

/* Sets a race camera's mode: 0 none, 1 course, 2 the car (its start intro while the
   countdown shows 2 or more), 3 the car, orbiting it. */
void camera_set_mode(void *car, RaceCamera *cam, unsigned int mode)
{
    int countdown;

    switch (mode) {
    case 0:
        cam->mode = CAMERA_MODE_NONE;
        break;
    case 1:
        cam->mode = CAMERA_MODE_COURSE;
        cam->car_mode = 0;
        break;
    case 2:
        countdown = start_countdown_seconds;
        cam->mode = CAMERA_MODE_CAR;
        if (countdown >= 2) {
            cam->car_mode = 1;
        } else {
            cam->car_mode = 0;
        }
        break;
    case 3:
        cam->mode = CAMERA_MODE_CAR;
        cam->car_mode = 2;
        break;
    }
}
