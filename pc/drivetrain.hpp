#pragma once
#include "wheel_contact.hpp"
namespace turismo {
int engine_torque(CarPhys&);
struct DriveForces {int front{},rear{},front_brake{},rear_brake{},previous_engine_speed{},geared_wheel_speed{},inverse_inertia{};};
DriveForces calculate_drive_forces(CarPhys&,std::array<signed char,4> controls);
void calculate_tire_forces(CarPhys&,int reference_speed);
void calculate_lateral_forces(CarPhys&);
// Continues the current car's drive/tire calculation in the shared native
// workspace. Tire curve descriptors must already refer to initialized arrays.
void integrate_axle_speeds(CarPhys&,int step_time);
// Uses the accumulated longitudinal/lateral forces in CarPhys. Does not move
// the position; that belongs to the course-wall-aware movement phase.
void integrate_body_velocity(CarPhys&,int inverse_inertia,int rolling_drag);
void step_gearbox(CarPhys&,std::array<signed char,4> controls,int previous_engine_speed,int geared_wheel_speed);
}
