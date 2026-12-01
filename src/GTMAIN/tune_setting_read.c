/* Setup screen: runs the load routine of a category's setting. */
#include "tune_setting.h"

void setup_invoke_handler(void (*fn)(void));

int tune_setting_read(int category, int index)
{
    void (*load)(void);

    switch (category) {
    case TUNE_SUSPENSION:
        load = k_gtmain_setup_suspension_read_cbs[index].read;
        break;
    case TUNE_ENGINE:
        load = k_gtmain_setup_engine_read_cbs[index].read;
        break;
    case TUNE_AERO: default:
        load = k_gtmain_setup_aero_read_cb[index].read;
        break;
    }
    setup_invoke_handler(load);
    return 0;
}
