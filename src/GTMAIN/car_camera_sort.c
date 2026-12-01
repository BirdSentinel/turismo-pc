/* Puts a car into the render list, sorted out from the active camera, and works out its
 * distance and scale from the camera. */
#include "race_camera.h"

extern int g_gtmain_car_render_sort_head;
extern int replay_mode;
extern int g_gtmain_active_camera_ptr;

void sort_car_by_camera_distance(CarSlot *car)
{
    register RaceCamera *cam __asm__("$5"); register int dx __asm__("$4"); register int dy __asm__("$3"); register int rz __asm__("$2"); register int dz __asm__("$6");
    unsigned int dist;
    int num;
    int flag;
    unsigned int scale;
    CarSlot *next;
    CarSlot *prev;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    dx = car->camera_delta[0] = car->world_pos[0] - cam->pos.x;
    dy = car->camera_delta[1] = car->world_pos[1] - cam->pos.y;
    rz = car->camera_delta[2] = car->world_pos[2] - cam->pos.z;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    dz = rz;
    if (dz < 0) dz = -dz;
    if (dx < dy) { dist = dx; dx = dy; dy = dist; }
    if (dx < dz) { dist = dx; dx = dz; dz = dist; }
    if (dy < dz) { dist = dy; dy = dz; dz = dist; }
    rz = dy >> 1;
    dist = dx + rz;
    rz = dz >> 2;
    dist += rz;
    scale = dist >> 16;
    flag = 0;
    num = 0x80000;
    if (replay_mode == 0) {
        switch (car->driver) {
        case 1:
        case 2:
            break;
        default:
            num = 0x18000;
            flag = 1;
            break;
        }
    }
    /* kept: a C divide brings the assembler's divide-by-zero check, which this code lacks */
    __asm__ volatile ("div $0, %0, %1" : : "r"(num), "r"(scale + 1));
    next = (CarSlot *)g_gtmain_car_render_sort_head;
    prev = 0;
    car->camera_dist = dist;
    for (; next != 0; next = next->render_next) {
        if (dist < next->camera_dist)
            break;
        prev = next;
    }
    if (prev == 0) {
        /* kept: the plain form compiles differently; cause not established */
        __asm__ volatile("lui $1, %%hi(g_gtmain_car_render_sort_head)
	"
                         "sw %1, %%lo(g_gtmain_car_render_sort_head)($1)"
                         : "=m"(g_gtmain_car_render_sort_head) : "r"(car));
    } else
        prev->render_next = car;
    __asm__ volatile ("mflo %0" : "=r"(scale));
    car->render_next = next;
    if (scale > 0x4000)
        scale = 0x4000;
    if (flag && scale < 0x400)
        scale = 0;
    car->camera_scale = scale;
}
