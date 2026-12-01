/* Tuning screen: the spring-rate sliders' values stored into the tuned car's setup. */
#include "car_setup.h"

extern short g_gtmain_slider_spring_rate_front_val;
extern short g_gtmain_slider_spring_rate_rear_val;
extern int g_gtmain_tune_car_record_ptr;

void setting_save_spring_rate(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->spring_f = g_gtmain_slider_spring_rate_front_val;
    (*car)->spring_r = g_gtmain_slider_spring_rate_rear_val;
}
