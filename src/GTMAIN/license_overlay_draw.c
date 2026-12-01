#include "license_description.h"

extern short g_gtmain_finish_phase;
int draw_license_transmission_select();
int draw_license_result_screen();
void draw_license_test_hud();

void draw_license_overlay(void)
{
    int v1;

    v1 = *(short *)&g_gtmain_finish_phase;
    switch (v1) {
    case 1:
        draw_license_test_description();
        break;
    case 2:
        draw_license_transmission_select();
        break;
    case 4:
        draw_license_result_screen();
        break;
    default:
        draw_license_test_hud();
        break;
    }
}
