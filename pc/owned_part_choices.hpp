#pragma once
#include "simulation_state.hpp"
#include <optional>
namespace turismo {
struct OwnedPartChoice {unsigned part=0;bool enabled=false;};
// Original fixed stage order; part zero is the factory configuration.
std::vector<OwnedPartChoice> owned_part_choices(const CarDatabase&,const SimulationState&,const CarSettings&,unsigned category);
bool fit_owned_part(const CarDatabase&,const SimulationState&,CarSettings&,unsigned category,unsigned choice);
// Summary row: original stage-label index, or no matching label ("----").
// Factory labels depend on whether compatible parts exist, not ownership.
std::optional<unsigned> fitted_part_stage(const CarDatabase&,const CarSettings&,unsigned category);
}
