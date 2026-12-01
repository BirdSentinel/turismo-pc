/* Tuning screen: the camber sliders' values stored into the tuned car's setup. */
#include "car_setup.h"

extern short g_gtmain_slider_camber_front_val;
extern short g_gtmain_slider_camber_rear_val;
extern int g_gtmain_tune_car_record_ptr;

void setting_save_camber(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->camber_f = g_gtmain_slider_camber_front_val;
    (*car)->camber_r = g_gtmain_slider_camber_rear_val;
}
