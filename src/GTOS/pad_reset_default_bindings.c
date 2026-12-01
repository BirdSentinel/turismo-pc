/* Restores one pad type's default bindings, leaving its axis settings. */
#include "pad_config.h"

void pad_reset_default_bindings(struct PadConfig *cfg, int kind)
{
    switch (kind) {
    case PAD_KIND_DIGITAL:
        cfg->digital = k_gtos_default_digital_ctrl_cfg;
        break;
    case PAD_KIND_NEGCON:
        cfg->negcon.bindings = k_gtos_default_negcon_ctrl_cfg.bindings;
        break;
    case PAD_KIND_ANALOG:
        cfg->analog.bindings = k_gtos_default_analog_ctrl_cfg.bindings;
        break;
    }
}
