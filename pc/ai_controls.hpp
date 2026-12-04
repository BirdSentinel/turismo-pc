#pragma once
#include "driving_lines.hpp"
#include "dynamics.hpp"
#include "driving_controls.hpp"
namespace turismo {
// Original AI input phase, called after force preparation and before integration.
PhysicsControls apply_ai_input(CarPhys&,const DrivingLines&,unsigned index,
    int countdown_frames,int clock_ticks,unsigned lap_limit);
// Original state-0 dispatch: the pit/finish autopilot still displays the
// player's pedal input, and service timers retain player control handling.
PhysicsControls apply_player_race_input(CarPhys&,DrivingInput,const DrivingLines&,unsigned index,
    int countdown_frames,int clock_ticks,unsigned lap_limit);
}
