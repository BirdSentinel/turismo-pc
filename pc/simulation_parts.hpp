#pragma once
#include "simulation_spec.hpp"
namespace turismo {
std::string simulation_part_name(const CarDatabase&,unsigned type,unsigned id,std::span<const std::uint8_t> notices);
struct SimulationFittedParts {
    struct Row {int x,y;std::string text;};
    std::string name;std::vector<Row> rows;
    SimulationFittedParts(const CarDatabase&,const CarSettings&,std::span<const std::uint8_t>);
    void draw(SimulationFont&)const;
};
}
