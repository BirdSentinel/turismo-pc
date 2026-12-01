/* Sets a camera's projection distance, rebuilds its view volume and loads its window centre
 * (OFX, OFY) and distance (H) into the GTE. */
#include "camera_view.h"
#include "camera_setup.h"

int camera_set_projection(int camera, int dist)
{
    CameraView *cam;
    int ofs;

    cam = (CameraView *)camera;
    cam->dist = dist;
    camera_build_frustum(cam);
    ofs = cam->cx;
    ofs <<= 16;
    __asm__ volatile ("ctc2 %0, $24" : : "r"(ofs));
    do {
        ofs = cam->cy;
        ofs <<= 16;
        __asm__ volatile ("ctc2 %0, $25" : : "r"(ofs));
        __asm__ volatile ("ctc2 %0, $26" : : "r"((unsigned short)cam->dist));
    } while (0);
}
