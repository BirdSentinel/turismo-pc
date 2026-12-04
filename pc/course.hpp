#pragma once
#include "course_assets.hpp"
#include "course_movie.hpp"
#include <string>
namespace turismo {
class CourseRuntime {
public:
    CourseRuntime(PrimitiveRenderer&,ArcadeMenuAssets&,const std::filesystem::path&);
    ~CourseRuntime();
    PrimitiveRenderer& renderer;
    CourseAssets assets;
    CourseMovie movie;
    std::vector<std::string> car_names;
    int requested_movie=-1;
    bool movie_paused=true;
};
}
