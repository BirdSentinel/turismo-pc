#pragma once
#include "powertrain_setup.hpp"
namespace turismo {
// Installs original chassis, engine, tire, suspension and aero parameters.
// Internal curve pointers require CarPhys to remain at its current address.
void initialize_car_parameters(CarPhys&,CarSpecification,int control_mode=0,int physics_mode=0);
}
