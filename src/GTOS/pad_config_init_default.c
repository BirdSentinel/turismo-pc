/* Fills a controller configuration from the defaults the first time it is used. */
#include "pad_config.h"

void pad_config_init_default(struct PadConfig *cfg)
{
    if (cfg->initialized == 0) {
        cfg->initialized = 1;
        cfg->digital = k_gtos_default_digital_ctrl_cfg;
        cfg->analog = k_gtos_default_analog_ctrl_cfg;
        cfg->negcon = k_gtos_default_negcon_ctrl_cfg;
    }
}
