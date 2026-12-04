#pragma once
#include "owned_part_choices.hpp"
#include "platform.hpp"
#include <functional>
namespace turismo {
class MenuAudio;
class RaceMusic;
enum class OwnedPartResult {Applied,Cancelled,Closed,FrameLimit};
struct OwnedPartScreenOptions {
    bool fast=false;unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,unsigned,std::span<const OwnedPartChoice>,const Image&)> observe;
    MenuAudio* shared_audio=nullptr;
    RaceMusic* shared_music=nullptr;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
OwnedPartResult run_owned_part_screen(Platform&,const std::filesystem::path&,const SimulationState&,CarSettings&,unsigned category,const OwnedPartScreenOptions& = {});
}
