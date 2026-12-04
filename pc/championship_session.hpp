#pragma once
#include "championship_progress.hpp"
#include "pit_session.hpp"
#include "quick_screen.hpp"
#include "champion_screen.hpp"
#include "result_menu.hpp"
#include "championship_points_screen.hpp"
#include "replay_browser.hpp"
#include "ending_movie.hpp"
namespace turismo {
struct ChampionshipSessionOptions {
    PitSessionOptions pit;
    RaceOptions race;
    QuickScreenOptions menu;
    ResultMenuOptions result;
    ChampionshipPointsOptions points;
    PrizeScreenOptions credits;
    ChampionScreenOptions champion;
    CarAwardScreenOptions car_award;
    std::filesystem::path replay_directory;
    ReplayBrowserOptions browser;
    RaceOptions playback;
    std::optional<std::uint32_t> prize_seed,paint_seed;
    std::function<void(const ChampionshipProgress&)> observe_stage;
    EndingMovieOptions ending;
    // GTEND returns to the front end, rather than the Simulation event page.
    std::function<void()> ending_finished;
};
// Owns one complete event attempt. Explicit Save remains the caller's job.
RaceAction run_championship_session(Platform&,const std::filesystem::path&,SimulationState&,unsigned series,const ChampionshipSessionOptions& = {});
// Final stage, shared by the live session and completion integration tests.
RaceAction finish_championship_session(Platform&,const std::filesystem::path&,SimulationState&,unsigned series,unsigned rank,const ChampionshipSessionOptions& = {});
}
