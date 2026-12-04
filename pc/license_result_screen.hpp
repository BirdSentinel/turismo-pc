#pragma once
#include "license_result.hpp"
#include "prize_screen.hpp"
namespace turismo {
struct LicenseResultScreenOptions {
    bool fast=false;unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const LicenseResultState&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    RaceMusic* music=nullptr;
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
struct LicenseResultScreenResult {PrizeScreenStatus status;LicenseResultDestination destination=LicenseResultDestination::None;};
LicenseResultScreenResult run_license_result_screen(Platform&,const std::filesystem::path&,LicenseResultMenu&,const LicenseResultScreenOptions& = {});
}
