/* NeGcon calibration page: moves the row cursor, skipping the rows of steering,
   accelerator or brake while that control is not bound to an analog axis (16 and up). */
#include "player_pad.h"

extern char g_gtos_analog_calib_axis_mode;
void menu_play_sfx(int);

int negcon_calib_move_cursor(int sel, PadState *pad, int slot, unsigned char *profile)
{
    int steer;
    int accel;
    int brake;
    int buttons;

    steer = profile[12];
    accel = profile[13];
    brake = profile[14];
    switch (g_gtos_analog_calib_axis_mode) {
    case 0:
    case 1:
        return sel;
    }
    buttons = pad->trig | pad->rep;
    if (buttons & 0x10) {
        menu_play_sfx(0);
        sel--;
        switch (sel) {
        case 7:
            sel = 5;
        case 5:
        case 6:
            if (brake >= 16) {
                break;
            }
            sel = 4;
        case 3:
        case 4:
            if (accel >= 16) {
                break;
            }
            sel = 1;
        case 0:
        case 1:
        case 2:
            if (steer >= 16) {
                break;
            }
        case -1:
            sel = 7;
            break;
        }
    } else if (buttons & 0x40) {
        menu_play_sfx(0);
        sel++;
        switch (sel) {
        case 8:
            sel = 0;
        case 0:
        case 1:
        case 2:
            if (steer >= 16) {
                break;
            }
            sel = 3;
        case 3:
        case 4:
            if (accel >= 16) {
                break;
            }
            sel = 5;
        case 5:
        case 6:
            if (brake >= 16) {
                break;
            }
            sel = 7;
            break;
        }
    }
    return sel;
}
