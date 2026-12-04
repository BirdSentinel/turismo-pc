#pragma once
#include "speed_test_types.hpp"
#include "result_menu.hpp"
#include "simulation_state.hpp"
namespace turismo {
ResultMenuAction finish_speed_test(Platform&,const std::filesystem::path&,SimulationState&,const RaceRequest&,const SpeedTestResult&,const ResultMenuOptions& = {});
}
