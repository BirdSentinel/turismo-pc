#ifndef PAD_BIND_ACTIONS_H
#define PAD_BIND_ACTIONS_H

#include <sys/types.h>

/* Accepted stick range, both ends inclusive. */
typedef struct {
    signed char lo;
    signed char hi;
} StickRange;

/* Analog-pad bindings: btn[] as on the digital pad; while btn[3] holds a stick
 * axis code (16 and up), stick_preset picks it and saved_btns keeps btn[3]
 * and btn[4] packed as two nibbles. */
typedef struct {
    u_char btn[9];
    StickRange accel;
    StickRange brake;
    u_char stick_preset;
    u_char saved_btns;
} AnalogBindings;

int pad_bind_digital_action(int row, int btn, unsigned char *bindings);
int pad_cycle_analog_axis(int row, int key, AnalogBindings *bind);
int pad_bind_analog_action(int row, int btn, AnalogBindings *bind);
int pad_toggle_negcon_steer(int row, int key, unsigned char *bindings);
int pad_bind_negcon_action(int row, int btn, unsigned char *bindings);

#endif
