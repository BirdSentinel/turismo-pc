#include "pad_bind_actions.h"

static int pad_config_read_key(unsigned short *a0)
{
    unsigned short b2 = a0[1];
    unsigned short b4 = a0[2];
    int r = 0;
    if (b2 & 8) {
        if (b4 & 0x10) {
            r = 4;
        }
        if (b4 & 0x40) {
            r = 6;
        }
        if (b4 & 0x80) {
            r = 7;
        }
        if (b4 & 0x20) {
            r = 5;
        }
    } else {
        if (b4 & 0x80) {
            r = -1;
        }
        if (b4 & 0x20) {
            r = -2;
        }
        if (b4 & 0x1000) {
            r = 12;
        }
        if (b4 & 0x8000) {
            r = 15;
        }
        if (b4 & 0x4000) {
            r = 14;
        }
        if (b4 & 0x2000) {
            r = 13;
        }
        if (b4 & 0x400) {
            r = 10;
        }
        if (b4 & 0x100) {
            r = 8;
        }
        if (b4 & 0x800) {
            r = 11;
        }
        if (b4 & 0x200) {
            r = 9;
        }
    }
    return r;
}

extern unsigned char g_gtos_pad_cfg_dev_kind[];
void pad_reset_default_bindings(char *, int);
void menu_play_sfx(int);

void pad_config_apply_input(int a0, int a1, int a2, char *a3)
{
    int kind = g_gtos_pad_cfg_dev_kind[a2];
    int key;

    if (a0 == 0) {
        return;
    }
    key = pad_config_read_key(a1);
    if (a0 == 1) {
        if (key == 13 || key == 14) {
            pad_reset_default_bindings(a3, kind);
            menu_play_sfx(5);
        }
        return;
    }
    switch (kind) {
    case 0:
        if (key > 0) {
            if (pad_bind_digital_action(a0, key, a3 + 1) != 0) {
                menu_play_sfx(5);
            } else {
                menu_play_sfx(6);
            }
        }
        break;
    case 1:
        if (key != 0) {
            if (key < 0) {
                if (pad_cycle_analog_axis(a0, key, (AnalogBindings *)(a3 + 26)) != 0) {
                    menu_play_sfx(5);
                }
            } else {
                if (pad_bind_analog_action(a0, key, (AnalogBindings *)(a3 + 26)) != 0) {
                    menu_play_sfx(5);
                } else {
                    menu_play_sfx(6);
                }
            }
        }
        break;
    case 2:
        if (key != 0) {
            if (key < 0) {
                if (pad_toggle_negcon_steer(a0, key, a3 + 10) != 0) {
                    menu_play_sfx(5);
                }
            } else {
                if (pad_bind_negcon_action(a0, key, a3 + 10) != 0) {
                    menu_play_sfx(5);
                } else {
                    menu_play_sfx(6);
                }
            }
        }
        break;
    }
}
