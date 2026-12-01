/* Setup screen: runs the save routine of a category's setting, then rebuilds the player's car spec. */
#include "tune_setting.h"

void rebuild_player_car_spec(void);
void setup_invoke_handler(void (*fn)(void));

int tune_setting_write(int category, int index)
{
    void (*save)(void);

    switch (category) {
    case TUNE_SUSPENSION:
        save = k_gtmain_setup_suspension_read_cbs[index].write;
        break;
    case TUNE_ENGINE:
        save = k_gtmain_setup_engine_read_cbs[index].write;
        break;
    case TUNE_AERO: default:
        save = k_gtmain_setup_aero_read_cb[index].write;
        break;
    }
    setup_invoke_handler(save);
    rebuild_player_car_spec();
    return 0;
}
