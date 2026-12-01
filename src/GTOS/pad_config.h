#ifndef GTOS_PAD_CONFIG_H
#define GTOS_PAD_CONFIG_H

/* Pad types a configuration holds bindings for. */
enum {
    PAD_KIND_DIGITAL,
    PAD_KIND_NEGCON,
    PAD_KIND_ANALOG
};

/* The button code bound to each of the nine driving actions. */
struct PadBindings {
    char button[9];
};

struct AnalogPadConfig {
    struct PadBindings bindings;
    char axis[7];
};

struct NegconConfig {
    struct PadBindings bindings;
    char axis[6];
};

/* A player's controller configuration: the bindings for each pad type and
   the analog pad's and neGcon's axis settings. */
struct PadConfig {
    unsigned char initialized;
    struct PadBindings digital;
    struct AnalogPadConfig analog;
    struct NegconConfig negcon;
};

extern struct PadBindings k_gtos_default_digital_ctrl_cfg;
extern struct AnalogPadConfig k_gtos_default_analog_ctrl_cfg;
extern struct NegconConfig k_gtos_default_negcon_ctrl_cfg;

#endif
