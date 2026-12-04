#pragma once
#include "race_assets.hpp"
#include <limits>
#include <optional>
namespace turismo {
using CoursePosition=std::array<std::int32_t,3>;
struct CourseSurface {
    unsigned sector{};
    std::array<unsigned char,3> attributes{7,4,0};
    std::int32_t height=std::numeric_limits<std::int32_t>::max();
    std::optional<std::size_t> polygon;
};
unsigned update_course_sector(const RaceCourseAssets&,unsigned,const CoursePosition&);
unsigned find_course_sector(const RaceCourseAssets&,const CoursePosition&);
int course_distance(const RaceCourseAssets&,unsigned,const CoursePosition&);
std::optional<std::size_t> find_surface_polygon(const RaceCourseAssets&,unsigned,const CoursePosition&);
std::int32_t interpolate_surface_height(const RaceCourseAssets&,unsigned,std::size_t,const CoursePosition&);
CourseSurface query_course_surface(const RaceCourseAssets&,unsigned,const CoursePosition&);
}
