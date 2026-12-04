#pragma once
#include "driver_camera.hpp"
#include "sky.hpp"
#include <functional>
namespace turismo {
// Shares the current textures, but confines all mirror writes to its rectangle.
void draw_rear_mirror(PrimitiveRenderer&,const SkyAssets&,const RaceCourseAssets&,const CourseView&,
    const std::function<void(ModelDrawQueue&,const CourseView&)>& cars={});
}
