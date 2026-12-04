#pragma once
#include "driving_controls.hpp"
#include "replay_input.hpp"
namespace turismo {
PlayerPad replay_pad(const PadState&);
DrivingInput decode_replay_pad(PlayerPad,bool suppress_controls=false);
}
