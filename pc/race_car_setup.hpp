#pragma once
#include "car_parameter_setup.hpp"
#include "race_car_pose.hpp"
namespace turismo {
// Installs the stationary car on a grid slot using the original model bounds,
// surface queries, suspension rest state and reset routines. Slot owns pointers
// into its own parameter storage and must not move afterward.
void place_race_car(CarSlot&,const RaceCourseAssets&,const CarModel&,CarSpecification,
                    unsigned grid_slot,int transmission,int handling,int frame_rate=30,int control_mode=0);
}
