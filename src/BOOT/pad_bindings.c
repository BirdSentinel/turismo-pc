/* Gives a player's pad bindings their defaults on first use. */
#include "pad_bindings.h"

static struct DigitalControllerBindings default_digital_bindings = { { 10, 11, 7, 14, 15, 12, 9, 8, 13 } };
static struct NegconControllerBindings k_boot_default_negcon_bindings = { { 10, 11, 16, 17, 18, 12, 4, 6, 13, -128, 8, 64, 16, -64, 16, -64 } };
static struct AnalogControllerBindings k_boot_default_analog_bindings = { { 10, 11, 18, 14, 15, 12, 9, 8, 13, 0, -1, 0, -1, 14, 15 } };

void init_pad_bindings(PadBindings *bindings)
{
    if (bindings->set == 0) {
        bindings->set = 1;
        bindings->digital = default_digital_bindings;
        bindings->negcon = k_boot_default_negcon_bindings;
        bindings->analog = k_boot_default_analog_bindings;
    }
}

asm(
    "\t.comm\tg_boot_pad_mgr_state, 100\n"
);
