/* Picks the camera to draw: the first player's, or for event kind 2 the
 * camera of whichever of the two players' cars ranks higher. */
#include "race_camera.h"

extern char g_gtmain_p1_camera_state[];
extern unsigned char g_gtmain_active_event_kind;

RaceCamera *camera_leading_car_preview(void)
{
    RaceCamera *p1 = (RaceCamera *)g_gtmain_p1_camera_state;
    RaceCamera *p2 = p1 + 1;
    if (g_gtmain_active_event_kind != 2) {
        return p1;
    }
    if (p1->car->phys.rank < p2->car->phys.rank) {
        return p1;
    }
    return p2;
}
