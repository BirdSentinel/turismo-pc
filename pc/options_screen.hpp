#pragma once
#include "game_options.hpp"
#include "platform.hpp"
#include "negcon_screen.hpp"
#include <functional>
namespace turismo {
class MenuAudio;
enum class OptionsAction {Back,Closed,FrameLimit};
struct OptionsScreenOptions {
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    bool fast=false;
    unsigned max_frames=0,language=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(const GameOptions&)> changed;
    std::function<void(unsigned,unsigned,unsigned,bool,const Image&)> observe;
    NegconScreenOptions calibration;
    // Only Configuration 3 (graphics), already in edit mode; Triangle returns.
    // Used by the race pause menu's Options entry.
    bool graphics_only=false;
};
OptionsAction run_options_screen(Platform&,const std::filesystem::path&,GameOptions&,const OptionsScreenOptions& = {});
// Configuration 3 alone (graphics_only), for screens without game options.
OptionsAction run_graphics_options_screen(Platform&,const std::filesystem::path&,OptionsScreenOptions = {});
}
