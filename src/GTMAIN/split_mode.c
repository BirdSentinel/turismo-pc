#include "split_mode.h"
#include "camera_setup.h"

extern char g_gtmain_split_screen_flag;
extern char g_gtmain_p1_camera_state[];

void update_split_mode(void)
{
    char *p0 = g_gtmain_p1_camera_state;
    char *p1 = g_gtmain_p1_camera_state + 276;
    int mode = SPLIT_HALVES;
    int old;
    int y1;
    int cy;

    if (*(short *)(p0 + 246) == 1 && *(short *)(p1 + 246) == 1 &&
        *(short *)(p0 + 248) != 0 && *(short *)(p1 + 248) != 0) {
        mode = SPLIT_SHARED;
    }
    old = g_gtmain_split_screen_flag;
    g_gtmain_split_screen_flag = mode;
    if (mode != old) {
        y1 = 240;
        cy = 104;
        if (mode == SPLIT_HALVES) {
            y1 = 120;
            cy = 52;
        }
        *(short *)(p0 + 6) = y1;
        *(short *)(p0 + 10) = cy;
        *(short *)(p1 + 6) = y1;
        *(short *)(p1 + 10) = cy;
        camera_build_frustum(p0);
        camera_build_frustum(p1);
    }
}
