#pragma once
#include "suspension.hpp"
extern "C" {
void car_update_body_pose(CarPhys*);
}
namespace turismo {
unsigned chase_view_yaw_gain(unsigned option);
void step_body_pose(std::span<CarSlot>,int frame_rate,bool countdown,unsigned yaw_gain,std::span<const int> pit_headings={});
}
