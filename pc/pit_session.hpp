#pragma once
#include "pit_screen.hpp"
#include "race.hpp"
#include "setup_menu_screen.hpp"
#include "parts_menu_screen.hpp"
#include "replay_browser.hpp"
namespace turismo {
struct PitSessionOptions {PitScreenOptions menu;RaceOptions practice;SetupMenuOptions setup;PartsMenuOptions parts;const SimulationState* inventory=nullptr;
    std::filesystem::path replay_directory;RaceOptions playback;ReplayBrowserOptions browser;
};
// Test Run returns to the same pit menu; other commands return to the session owner.
PitScreenResult run_pit_session(Platform&,const std::filesystem::path&,CarSettings&,ChampionshipRace,PitMenu&,const PitSessionOptions& = {});
PitScreenResult run_garage_pit_session(Platform&,const std::filesystem::path&,SimulationState&,ChampionshipRace,PitMenu&,const PitSessionOptions& = {});
}
