#pragma once
#include "driving_controls.hpp"
#include "race_assets.hpp"
namespace turismo {
// Single player physics phases in step_race_physics order; standings,
// race clock, opponents and render pose are owned by the race session.
void step_player_physics(const RaceCourseAssets&,CarSlot&,const PadState&,int rate,bool countdown);
}
