/* Per-frame finish sequence for races and license tests. */

#include "race_finish_update.h"

extern char g_gtmain_mirror_render_enable;
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern char g_gtmain_p1_camera_state[];
extern char g_gtmain_car_slots[];
extern unsigned char g_gtmain_active_event_kind;

void camera_set_mode();
void championship_finish_update();
void special_event_finish_update();
void arcade_finish_update();
void time_attack_finish_update();
void battle_finish_update();

void race_finish_update(void)
{
    if (g_gtmain_finish_phase != 0) {
        switch (g_gtmain_active_event_kind) {
        case 0:
            arcade_finish_update();
            break;
        case 1:
            time_attack_finish_update();
            break;
        case 2:
            battle_finish_update();
            break;
        case 3:
            championship_finish_update();
            break;
        case 4:
            if (g_gtmain_finish_phase == 3) {
                if (--g_gtmain_finish_phase_timer == -1) {
                    camera_set_mode(g_gtmain_car_slots, g_gtmain_p1_camera_state, 3);
                    g_gtmain_finish_phase = 4;
                    g_gtmain_finish_phase_timer = 0;
                    g_gtmain_mirror_render_enable = 0;
                }
            }
            break;
        case 5:
            special_event_finish_update();
            break;
        }
    }
}
