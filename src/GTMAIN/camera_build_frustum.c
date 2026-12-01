#include "camera_setup.h"

void camera_set_frustum();
void camera_update_viewport_bounds();

void camera_build_frustum(void *cam)
{
    camera_set_frustum(cam);
    camera_update_viewport_bounds(cam);
}
