#pragma once
#include "owned_part_screen.hpp"
#include "parts_navigation.hpp"
namespace turismo {
enum class PartsMenuResult {Back,Setup,Closed,FrameLimit};
struct PartsMenuOptions {
    bool fast=false;unsigned max_frames=0;
    OwnedPartScreenOptions list;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const PartsNavigation&,const Image&)> observe;
    MenuAudio* shared_audio=nullptr;
    RaceMusic* shared_music=nullptr;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
PartsMenuResult run_parts_menu(Platform&,const std::filesystem::path&,const SimulationState&,CarSettings&,const PartsMenuOptions& = {});
}
