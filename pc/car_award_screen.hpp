#pragma once
#include "prize_screen.hpp"
namespace turismo {
struct CarAwardScreenOptions {
    bool fast=false;unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,unsigned,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    RaceMusic* music=nullptr;
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
};
PrizeScreenResult run_car_award_screen(Platform&,const std::filesystem::path&,const CarAwardScreenOptions& = {});
}
