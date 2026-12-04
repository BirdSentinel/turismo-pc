#pragma once
#include "simulation_car_stats.hpp"
#include "simulation_font.hpp"
#include <string>
namespace turismo {
struct SimulationSpec {
    std::string name;
    std::array<std::string,16> labels,values;
    SimulationSpec(const CarDatabase&,const CarSettings&,std::span<const std::uint8_t> notices,bool tuned=true);
    void draw(PrimitiveRenderer&,SimulationFont&)const;
};
}
