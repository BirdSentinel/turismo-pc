#pragma once
#include "setup_page_values.hpp"
#include "platform.hpp"
#include <functional>
namespace turismo {
class MenuAudio;
class RaceMusic;
enum class SetupMenuResult {Back,ChangeParts,Closed,FrameLimit};
struct SetupMenuOptions {
    MenuAudio* shared_audio=nullptr;
    RaceMusic* shared_music=nullptr;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const SetupNavigation&,const SetupSliders*,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
SetupMenuResult run_setup_menu(Platform&,const std::filesystem::path&,CarSettings&,const SetupMenuOptions& = {});
}
