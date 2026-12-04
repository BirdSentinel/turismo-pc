#pragma once
#include "race.hpp"
#include "speed_test_result.hpp"
#include "quick_screen.hpp"
#include "replay_browser.hpp"
namespace turismo {
struct SpeedTestSessionOptions {
    RaceOptions race,playback;
    ResultMenuOptions result;
    QuickScreenOptions menu;
    ReplayBrowserOptions browser;
    std::filesystem::path replay_directory;
};
RaceAction run_speed_test_session(Platform&,const std::filesystem::path&,SimulationState&,unsigned kind,const SpeedTestSessionOptions& = {});
}
