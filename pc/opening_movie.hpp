#pragma once
#include "platform.hpp"
#include <functional>
namespace turismo {
enum class MovieAction {Finished,Skipped,Closed,TickLimit};
struct OpeningMovieOptions {
    bool fast=false;
    unsigned max_ticks=0;
    std::function<void(unsigned)> before_tick;
    std::function<void(unsigned,unsigned,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
MovieAction run_opening_movie(Platform&,const std::filesystem::path&,const OpeningMovieOptions& = {});
}
