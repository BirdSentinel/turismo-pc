#pragma once
#include "dynamics.hpp"
#include "course_walls.hpp"
namespace turismo {
// Original advance/rewind, wall response and sliding pass. Car-to-car
// separation follows the wall pass when between_cars is enabled.
void advance_course_collisions(const RaceCourseAssets&,std::span<CarSlot>,std::span<const PhysicsDelta>,bool countdown=false,bool between_cars=false);
// Starts the original double-buffered car collision history for a new race.
void reset_car_collisions();
}
