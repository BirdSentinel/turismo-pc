/* The race camera's countdown update: car_mode drops to 0 once fewer than two countdown seconds remain. */
#include "race_camera.h"

extern short start_countdown_seconds;

void camera_update_countdown(RaceCamera *cam)
{
    if (start_countdown_seconds < 2) {
        cam->car_mode = 0;
    }
    camera_update_start_intro(cam);
}
