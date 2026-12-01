/* What the active race camera shows: the view from the front bumper, and
   whether it follows a given car. */
#include "race_camera.h"

extern int g_gtmain_active_camera_ptr;

int camera_is_forward_bumper(void)
{
    RaceCamera *cam;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    if (cam->in_car != 0 && cam->look_back == 0) {
        return 1;
    }
    return 0;
}

int camera_follows_car(CarSlot *car)
{
    RaceCamera *cam;
    int mode;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    mode = cam->car_mode;
    if (mode < 2) {
        if (mode >= 0) {
            if (cam->car == car) {
                return 1;
            }
        }
    }
    return 0;
}

int printf(const char *, ...);
long long __negdi2(long long);
unsigned long long __udivmoddi4(unsigned long long, unsigned long long, unsigned long long *);

long long __divdi3(long long u, long long v)
{
    int c;
    long long uu;
    long long vv;
    long long w;
    unsigned int ra;

    c = 0;
    if (v == 0) {
        __asm__ volatile ("move %0,$31" : "=r" (ra));
        printf("Division by Zero, called by %08X\n", ra);
        return 0;
    }
    uu = u;
    vv = v;
    if (uu < 0) {
        c = ~c;
        uu = __negdi2(uu);
    }
    if (vv < 0) {
        c = ~c;
        vv = __negdi2(vv);
    }
    w = __udivmoddi4(uu, vv, 0);
    if (c) {
        w = __negdi2(w);
    }
    return w;
}
