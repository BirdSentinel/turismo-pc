#pragma once
#include "dynamics.hpp"
namespace turismo {
struct DrivingInput {
    std::uint16_t flags{};
    std::int16_t steer{},brake{},throttle{};
    std::int8_t shift{},reverse{},handbrake{};
    std::uint8_t padding{};
};
DrivingInput driving_input(const PadState&);
// Invoke after prepare_car_forces and before integrate_car_forces.
PhysicsControls apply_driving_input(CarPhys&,DrivingInput,unsigned player=0);
}
