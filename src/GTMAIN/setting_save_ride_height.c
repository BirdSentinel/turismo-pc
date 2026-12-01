/* Tuning screen: the ride-height sliders' values stored into the tuned car's setup. */
#include "car_setup.h"

extern short g_gtmain_slider_ride_height_front_val;
extern short g_gtmain_slider_ride_height_rear_val;
extern int g_gtmain_tune_car_record_ptr;

void setting_save_ride_height(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->ride_height_f = g_gtmain_slider_ride_height_front_val;
    (*car)->ride_height_r = g_gtmain_slider_ride_height_rear_val;
}
