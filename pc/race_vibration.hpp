#pragma once
#include "platform.hpp"
extern "C" {
#include "../src/GTMAIN/car_physics.h"
}
namespace turismo {
void update_race_vibration(Platform&,std::span<const CarSlot>,bool enabled,bool replay,bool finished,bool paused);
}
