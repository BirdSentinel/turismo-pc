#pragma once
#include "opening_movie.hpp"
#include "ending_credits.hpp"
namespace turismo {
struct EndingMovieOptions {
    bool fast=false;
    unsigned max_ticks=0;
    std::function<void(unsigned)> before_tick;
    std::function<void(unsigned,unsigned,const EndingCreditsFrame&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
MovieAction run_ending_movie(Platform&,const std::filesystem::path&,const EndingMovieOptions& = {});
}
