#include "race_finish_update.h"
#include "split_mode.h"

extern short g_gtmain_finish_phase;
extern int g_gtmain_pause_active;
extern char g_gtmain_p1_camera_state[];
extern char g_gtmain_p2_camera_state[];
extern int g_gtmain_active_event_kind;
void camera_update();
void update_race_cars();
void update_player_pads();
void update_license_screen();
int stop_all_pad_vibration();
void tick_start_countdown();
void update_race_audio();
void update_pause_menu();
void update_race_timers();
void update_smoke_particles();
void race_hud_overlay_update(void);

void race_update(void)
{
    int mode;
    int was_paused;
    int paused;

    update_player_pads();
    mode = g_gtmain_finish_phase;
    was_paused = *(signed char *)&g_gtmain_pause_active;
    switch (mode) {
    case 0:
        update_pause_menu();
        break;
    case 1:
    case 2:
    case 4:
        update_license_screen();
        break;
    }
    paused = *(signed char *)&g_gtmain_pause_active;
    update_race_audio(was_paused, paused);
    if ((was_paused | paused) == 0) {
        tick_start_countdown();
        race_finish_update();
        update_smoke_particles();
        update_race_cars();
        update_race_timers();
        camera_update(g_gtmain_p1_camera_state);
        if (*(unsigned char *)&g_gtmain_active_event_kind == 2) {
            camera_update(g_gtmain_p2_camera_state);
            update_split_mode();
        }
        race_hud_overlay_update();
    } else {
        stop_all_pad_vibration();
    }
}
