#include "car_view.h"
#include "camera_setup.h"

extern int g_gtmain_hud_minimap_hide_flag;
extern int g_gtmain_default_camera_preset;
extern unsigned char g_gtmain_active_event_kind;
int crt_memset();

void init_camera(char *cam, char *car, char *pad)
{
    char *v1;
    char *v2;

    v1 = cam;
    v2 = cam;
    crt_memset(cam, 0, 0x114);
    *(short *)(cam + 4) = 320;
    *(short *)(cam + 8) = 160;
    *(short *)(cam + 0xc) = 164;
    *(short *)(cam + 0xe) = 48;
    *(short *)cam = 0;
    *(short *)(cam + 2) = 0;
    *(short *)(cam + 0x10) = 32;
    if (g_gtmain_active_event_kind != 2) {
        *(short *)(cam + 6) = 240;
        *(short *)(cam + 0xa) = 104;
    } else {
        *(short *)(v2 + 6) = 120;
        *(short *)(v2 + 0xa) = 52;
    }
    camera_build_frustum(v1);
    *(char **)(cam + 0xb4) = car;
    *(char **)(cam + 0xb8) = pad;
    *(short *)(cam + 0x106) = 214;
#if defined(VERSION_US) || defined(VERSION_EU)
    *(short *)(cam + 0x102) = *(unsigned char *)&g_gtmain_default_camera_preset;
    *(short *)(cam + 0x104) = ((unsigned char *)&g_gtmain_hud_minimap_hide_flag)[1];
#else
    if (*(unsigned char *)&g_gtmain_default_camera_preset != 0) {
        *(short *)(cam + 0x102) = 1;
        *(short *)(cam + 0x104) = 1;
    }
#endif
}
