/* Race camera behind the driven car: one control looks back while held, another steps the
 * chase view, which the shown view follows; view 0 is from the car. */
#include "race_camera.h"

#if defined(VERSION_US)
extern short g_gtmain_us_session_options_block;
#define UPDATE_SETTING g_gtmain_us_session_options_block
#elif defined(VERSION_EU)
extern short g_gtmain_eu_session_camera_setting;
#define UPDATE_SETTING g_gtmain_eu_session_camera_setting
#else
extern int g_gtmain_session_camera_setting;
#define UPDATE_SETTING (*(short *)&g_gtmain_session_camera_setting)
#endif

extern int replay_mode;
void camera_cycle_car(RaceCamera *cam, int buttons);
void camera_update_replay_angle(char *);

void camera_update_driver(RaceCamera *cam)
{
    PlayerPad *pad;
    int replay;
    unsigned short trig;
    unsigned short buttons;
    unsigned short pressed;
    int view;
#if defined(VERSION_US) || defined(VERSION_EU)
    int result;
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
    int view_cur;
#endif
    int mode;

    pad = cam->pad;
    trig = pad->raw.trig;
    replay = replay_mode;
    buttons = pad->buttons;
    pressed = pad->pressed;
    mode = (unsigned char)(buttons & 0x100);
    if (replay == 1) {
        camera_cycle_car(cam, trig);
    }
    if (!mode) {
        if ((buttons & 0x100) != 0) {
            cam->look_back = 1;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        view = cam->chase_view;
        if ((pressed & 0x200) != 0) {
            if (view >= 2) {
                view = 0;
            } else {
                ++view;
            }
        }
        result = view;
        if (view) {
            view = result;
        }
        cam->chase_view = result;
        cam->chase_view_cur = result;
        if (result <= 0)
#else
        view = cam->chase_view;
        view_cur = cam->chase_view_cur;
        if ((pressed & 0x200) != 0) {
            if (view > 0) {
                view = 0;
            } else {
                ++view;
            }
        }
        {
            int increasing = view_cur < view;
            int target = view;
            if (increasing) {
                ++view_cur;
            } else if (target < view_cur) {
                --view_cur;
                if (view_cur < 0) {
                    view_cur = 0;
                }
            }
        }
        cam->chase_view = view;
        cam->chase_view_cur = view_cur;
        if (view_cur <= 0)
#endif
        {
            cam->in_car = 1;
        }
        cam->proj_dist = UPDATE_SETTING;
        camera_update_chase(cam);
    } else {
        camera_update_replay_angle((char *)cam);
    }
}
