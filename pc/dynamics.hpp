#pragma once
#include "drivetrain.hpp"
namespace turismo {
using PhysicsControls=std::array<signed char,4>;
using PhysicsDelta=std::array<int,4>; // physics x, z, height, yaw
// Input assists run between these phases so they see the current wheel loads
// and slip angles, as in update_car_physics.
void prepare_car_forces(std::span<CarSlot>,bool countdown=false);
std::vector<PhysicsDelta> integrate_car_forces(std::span<CarSlot>,std::span<const PhysicsControls>);
// Consumes already processed pedals/steering and gearbox control bytes.
// Surface contacts and suspension come from their own phases. Returned deltas
// must pass through course collision handling before updating positions.
std::vector<PhysicsDelta> step_car_forces(std::span<CarSlot>,std::span<const PhysicsControls>,bool countdown=false);
}
