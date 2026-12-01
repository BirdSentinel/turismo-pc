/* A camera's window edges as slopes over its projection distance (4.12), and its window
 * corners. */
#include "camera_view.h"

void camera_build_window_slopes(CameraView *cam)
{
    register int left __asm__("$7");
    register int right __asm__("$6");
    register int top __asm__("$5");
    register int bottom __asm__("$3");

    left = ((cam->x0 - cam->cx) << 12) / cam->dist;
    __asm__("" : : : "memory");
    right = ((cam->x1 - cam->cx) << 12) / cam->dist;
    __asm__("" : : : "memory");
    top = ((cam->cy - cam->y0) << 12) / cam->dist;
    __asm__("" : : : "memory");
    bottom = ((cam->cy - cam->y1) << 12) / cam->dist;
    __asm__("" : : : "memory");
    {
        unsigned short x0;
        cam->corners[0] = cam->x0;
        cam->corners[1] = cam->y0;
        cam->corners[2] = cam->x1;
        cam->corners[3] = cam->y0;
        cam->corners[4] = cam->x0;
        cam->corners[5] = cam->y1;
        cam->corners[6] = cam->x1;
        cam->corners[7] = cam->y1;
        x0 = cam->x0;
        cam->edge_left = left;
        cam->edge_right = right;
        cam->edge_top = top;
        cam->edge_bottom = bottom;
        __asm__("" : : : "memory");
        cam->clip_left = x0;
        __asm__("" : : : "memory");
    }
    cam->clip_top = cam->y0;
    cam->clip_right = cam->x1;
    cam->clip_bottom = cam->y1;
}
