#pragma once
#include "race.hpp"
#include "quick_screen.hpp"
#include "result_menu.hpp"
#include "replay_browser.hpp"
namespace turismo {
struct SimulationTimeTrialOptions {
    std::span<std::uint8_t> state;
    RaceOptions race;
    QuickScreenOptions menu;
    ResultMenuOptions result;
    std::filesystem::path replay_directory;
    ReplayBrowserOptions browser;
    RaceOptions playback;
};
ResultMenuAction finish_simulation_time_trial(Platform&,const std::filesystem::path&,const RaceRequest&,const TimeAttackResult&,std::span<std::uint8_t> state,const ResultMenuOptions& = {});
RaceAction run_simulation_time_trial(Platform&,const std::filesystem::path&,unsigned course,const CarSettings&,const SimulationTimeTrialOptions& = {});
}
