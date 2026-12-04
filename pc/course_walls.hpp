#pragma once
#include "race_assets.hpp"
namespace turismo {
struct WallSweep {
    std::array<std::int32_t,2> from{},to{}; // world x,z (physics coordinates *16)
    int fraction=4096;
    std::int16_t hit_nz{},hit_nx{};
};
// Matches course_walls_intersect's fixed point matrix products and strict
// sign crossing tests, without the PS1 geometry coprocessor.
void intersect_course_walls(const RaceCourseAssets&,unsigned block,WallSweep&);
void probe_course_walls(const RaceCourseAssets&,unsigned sector,WallSweep&);
}
