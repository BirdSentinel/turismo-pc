/* Tuning screen: the turbo boost slider's value stored as the tuned car's wastegate setting. */
#include "car_setup.h"

extern short g_gtmain_slider_turbo_boost_val;
extern int g_gtmain_tune_car_record_ptr;
void rebuild_player_car_spec();

void setting_save_turbo_boost(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->wastegate = g_gtmain_slider_turbo_boost_val;
    rebuild_player_car_spec();
}
