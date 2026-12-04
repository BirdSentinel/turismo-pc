#pragma once
#include "race_assets.hpp"
#include "fixed_math.hpp"
#include <optional>
namespace turismo {
struct CourseCameraEvent {
    unsigned type{},lap_min{},lap_max{},sector{};
    int start{},end{};
    std::size_t offset{},limit{};
};
std::optional<CourseCameraEvent> find_course_camera(const RaceCourseAssets&,int lap,int distance);
unsigned course_camera_fraction(const RaceCourseAssets&,const CourseCameraEvent&,int distance);
LongVector sample_camera_path(std::span<const std::uint8_t> path,unsigned fraction);
}
