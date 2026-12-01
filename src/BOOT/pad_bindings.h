#ifndef PAD_BINDINGS_H
#define PAD_BINDINGS_H

struct DigitalControllerBindings {
    char b[9];
};

struct NegconControllerBindings {
    char b[16];
};

struct AnalogControllerBindings {
    char b[15];
};

/* A player's button maps, one per controller type; set is nonzero once they
   hold their defaults. The negCon map's last seven bytes are its steer,
   accel and brake calibration. */
typedef struct PadBindings {
    unsigned char set;
    struct DigitalControllerBindings digital;
    struct NegconControllerBindings negcon;
    struct AnalogControllerBindings analog;
} PadBindings;

void init_pad_bindings(PadBindings *bindings);

#endif
