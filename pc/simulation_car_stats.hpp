#pragma once
#include "car_database.hpp"
namespace turismo {
struct SimulationCarStats {
    int peak_power{},power_rpm{},peak_torque{},torque_rpm{};
    unsigned mass_kg{},drivetrain{};
};
SimulationCarStats simulation_car_stats(const CarDatabase&,const CarSettings&);
}
