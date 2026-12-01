/* Options-screen controller set-up: binds the pressed button to the selected row
 * for the digital pad, the analog pad and the NeGcon, swapping out its old owner. */
#include <sys/types.h>
#include <stdio.h>
#include "pad_digital_binding.h"
#include "pad_bind_actions.h"

static unsigned char k_gtos_analog_stick_axis_codes[12] = {
    0xfe, 0x11, 0x10, 0x13, 0x12, 0x11, 0x10, 0x13, 0x12, 0x00, 0x00, 0x00,
};
static StickRange k_gtos_analog_stick_accel_bounds[10] = {
    { 0, 0 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { 0, 0 },
};
static StickRange k_gtos_analog_stick_brake_bounds[10] = {
    { 0, 0 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { 0, 0 },
};
int negcon_btn_to_axis(int);
int negcon_axis_to_btn(int);
static void pad_replace_analog_binding(int old_btn, int new_btn, AnalogBindings *bind);
static void pad_replace_negcon_binding(int old_btn, int new_btn, unsigned char *bindings);

int pad_bind_digital_action(int row, int btn, unsigned char *bindings)
{
    int changed = 1;

    switch (row) {
    case 3:
        pad_replace_digital_binding(btn, bindings[3], bindings);
        bindings[3] = btn;
        break;
    case 4:
        pad_replace_digital_binding(btn, bindings[4], bindings);
        bindings[4] = btn;
        break;
    case 5:
        pad_replace_digital_binding(btn, bindings[5], bindings);
        bindings[5] = btn;
        break;
    case 6:
        pad_replace_digital_binding(btn, bindings[8], bindings);
        bindings[8] = btn;
        break;
    case 7:
        pad_replace_digital_binding(btn, bindings[6], bindings);
        bindings[6] = btn;
        break;
    case 8:
        pad_replace_digital_binding(btn, bindings[7], bindings);
        bindings[7] = btn;
        break;
    case 9:
        pad_replace_digital_binding(btn, bindings[0], bindings);
        bindings[0] = btn;
        break;
    case 10:
        pad_replace_digital_binding(btn, bindings[1], bindings);
        bindings[1] = btn;
        break;
    default:
        changed = 0;
        break;
    }
    printf("push %d::%d\n", row, btn);
    return changed;
}

int pad_cycle_analog_axis(int row, int key, AnalogBindings *bind)
{
    int changed = 1;

    switch (row) {
    case 3:
    case 4:
        if (bind->btn[3] < 16) {
            bind->saved_btns = (bind->btn[3] << 4) | bind->btn[4];
            switch (key) {
            case -1:
                bind->stick_preset = 8;
                break;
            case -2:
                bind->stick_preset = 1;
                break;
            }
            bind->btn[3] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
            bind->btn[4] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
            bind->accel = k_gtos_analog_stick_accel_bounds[bind->stick_preset];
            bind->brake = k_gtos_analog_stick_brake_bounds[bind->stick_preset];
        } else {
            switch (key) {
            case -1:
                --bind->stick_preset;
                break;
            case -2:
                if (++bind->stick_preset >= 9)
                    bind->stick_preset = 0;
                break;
            }
            if (bind->stick_preset == 0) {
                bind->btn[3] = bind->saved_btns >> 4;
                bind->btn[4] = bind->saved_btns & 15;
            } else {
                bind->btn[3] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
                bind->btn[4] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
                bind->accel = k_gtos_analog_stick_accel_bounds[bind->stick_preset];
                bind->brake = k_gtos_analog_stick_brake_bounds[bind->stick_preset];
            }
        }
        break;
    case 2:
        switch (bind->btn[2]) {
        case 7:
            switch (key) {
            case -1:
                bind->btn[2] = 16;
                break;
            case -2:
                bind->btn[2] = 18;
                break;
            }
            break;
        case 18:
            switch (key) {
            case -1:
                bind->btn[2] = 7;
                break;
            case -2:
                bind->btn[2] = 16;
                break;
            }
            break;
        case 16:
            switch (key) {
            case -1:
                bind->btn[2] = 18;
                break;
            case -2:
                bind->btn[2] = 7;
                break;
            }
            break;
        default:
            bind->btn[2] = 18;
            break;
        }
        break;
    default:
        changed = 0;
        break;
    }
    return changed;
}

static void pad_replace_analog_binding(int old_btn, int new_btn, AnalogBindings *bind)
{
    unsigned char first = bind->btn[3];

    if (first >= 16) {
        unsigned char saved = bind->saved_btns;
        int hi = saved >> 4;
        unsigned char lo = saved & 15;

        if (hi == old_btn) {
            bind->saved_btns = lo | (new_btn << 4);
            return;
        }
        if (lo == old_btn) {
            bind->saved_btns = (hi << 4) | new_btn;
            return;
        }
    } else {
        if (first == old_btn) {
            bind->btn[3] = new_btn;
            return;
        }
        if (bind->btn[4] == old_btn) {
            bind->btn[4] = new_btn;
            return;
        }
    }
    if (bind->btn[5] == old_btn) {
        bind->btn[5] = new_btn;
    } else if (bind->btn[8] == old_btn) {
        bind->btn[8] = new_btn;
    } else if (bind->btn[6] == old_btn) {
        bind->btn[6] = new_btn;
    } else if (bind->btn[7] == old_btn) {
        bind->btn[7] = new_btn;
    } else if (bind->btn[0] == old_btn) {
        bind->btn[0] = new_btn;
    } else if (bind->btn[1] == old_btn) {
        bind->btn[1] = new_btn;
    }
}

int pad_bind_analog_action(int row, int btn, AnalogBindings *bind)
{
    int changed = 1;
    u_char *slots = bind->btn; /* kept: the plain form compiles differently; cause not established */

    switch (row) {
    case 3:
        if (bind->btn[3] >= 16) {
            bind->stick_preset = 0;
            bind->btn[3] = bind->saved_btns >> 4;
            bind->btn[4] = bind->saved_btns & 15;
        }
        pad_replace_analog_binding(btn, slots[3], bind);
        slots[3] = btn;
        break;
    case 4:
        if (bind->btn[3] >= 16) {
            bind->stick_preset = 0;
            bind->btn[3] = bind->saved_btns >> 4;
            bind->btn[4] = bind->saved_btns & 15;
        }
        pad_replace_analog_binding(btn, slots[4], bind);
        slots[4] = btn;
        break;
    case 5:
        pad_replace_analog_binding(btn, slots[5], bind);
        slots[5] = btn;
        break;
    case 6:
        pad_replace_analog_binding(btn, slots[8], bind);
        slots[8] = btn;
        break;
    case 7:
        pad_replace_analog_binding(btn, slots[6], bind);
        slots[6] = btn;
        break;
    case 8:
        pad_replace_analog_binding(btn, slots[7], bind);
        slots[7] = btn;
        break;
    case 9:
        pad_replace_analog_binding(btn, slots[0], bind);
        slots[0] = btn;
        break;
    case 10:
        pad_replace_analog_binding(btn, slots[1], bind);
        slots[1] = btn;
        break;
    default:
        changed = 0;
        break;
    }
    printf("push %d::%d\n", row, btn);
    return changed;
}

int pad_toggle_negcon_steer(int row, int key, unsigned char *bindings)
{
    int changed = 1;

    if (row == 2) {
        switch (bindings[2]) {
        case 7:
            bindings[2] = 16;
            break;
        case 16:
            bindings[2] = 7;
            break;
        default:
            bindings[2] = 16;
            break;
        }
    } else {
        changed = 0;
    }
    return changed;
}

static void pad_replace_negcon_binding(int old_btn, int new_btn, unsigned char *bindings)
{
    if (bindings[3] == negcon_btn_to_axis(old_btn)) {
        bindings[3] = negcon_btn_to_axis(new_btn);
    } else if (bindings[4] == negcon_btn_to_axis(old_btn)) {
        bindings[4] = negcon_btn_to_axis(new_btn);
    } else if (bindings[5] == old_btn) {
        bindings[5] = new_btn;
    } else if (bindings[8] == old_btn) {
        bindings[8] = new_btn;
    } else if (bindings[6] == old_btn) {
        bindings[6] = new_btn;
    } else if (bindings[7] == old_btn) {
        bindings[7] = new_btn;
    } else if (bindings[0] == old_btn) {
        bindings[0] = new_btn;
    } else if (bindings[1] == old_btn) {
        bindings[1] = new_btn;
    }
}

int pad_bind_negcon_action(int row, int btn, unsigned char *bindings)
{
    int changed = 1;

    switch (row) {
    case 3:
        pad_replace_negcon_binding(btn, negcon_axis_to_btn(bindings[3]), bindings);
        bindings[3] = negcon_btn_to_axis(btn);
        break;
    case 4:
        pad_replace_negcon_binding(btn, negcon_axis_to_btn(bindings[4]), bindings);
        bindings[4] = negcon_btn_to_axis(btn);
        break;
    case 5:
        pad_replace_negcon_binding(btn, bindings[5], bindings);
        bindings[5] = btn;
        break;
    case 6:
        pad_replace_negcon_binding(btn, bindings[8], bindings);
        bindings[8] = btn;
        break;
    case 7:
        pad_replace_negcon_binding(btn, bindings[6], bindings);
        bindings[6] = btn;
        break;
    case 8:
        pad_replace_negcon_binding(btn, bindings[7], bindings);
        bindings[7] = btn;
        break;
    case 9:
        pad_replace_negcon_binding(btn, bindings[0], bindings);
        bindings[0] = btn;
        break;
    case 10:
        pad_replace_negcon_binding(btn, bindings[1], bindings);
        bindings[1] = btn;
        break;
    default:
        changed = 0;
        break;
    }
    printf("push %d::%d\n", row, btn);
    return changed;
}
