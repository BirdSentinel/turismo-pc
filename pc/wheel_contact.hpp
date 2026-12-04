#pragma once
#include "course_surface.hpp"
#include "wheel_contact_types.h"
extern "C" {
#include "../src/GTMAIN/car_physics.h"
}
namespace turismo {
using WheelContactSample=NativeWheelContactSample;
// Positions in CarPhys are x,z,height at 1/16 course-world scale.
void sample_wheel_contacts(const RaceCourseAssets&,std::span<CarSlot>,std::span<WheelContactSample>);
}
