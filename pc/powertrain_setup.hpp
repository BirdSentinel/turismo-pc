#pragma once
#include "car_database.hpp"
#include "wheel_contact.hpp"
namespace turismo {
// Curve pointers refer to cfg's own storage: cfg must remain at this address.
// Only engine/transmission fields are initialized; chassis/tire/suspension
// parameters are initialized separately before a complete physics step.
void initialize_powertrain(CarCfg& cfg,CarSpecification specification);
}
