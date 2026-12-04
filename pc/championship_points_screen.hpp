#pragma once
#include "championship_table.hpp"
#include "championship_finish.hpp"
#include "platform.hpp"
namespace turismo {
enum class ChampionshipPointsAction {Next,Closed,FrameLimit};
struct ChampionshipPointsOptions {
    bool fast=false;unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const ChampionshipFinishSequence&,const Image&)> observe;
};
// Continues after the race classification. Replay remains unavailable here
// until championship replay streams are supported by the race runner.
ChampionshipPointsAction run_championship_points_screen(Platform&,const std::filesystem::path&,const ChampionshipTable&,const ChampionshipPointsOptions& = {});
}
