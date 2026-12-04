#pragma once
#include "prize_menu.hpp"
#include "platform.hpp"
namespace turismo {
class RaceMusic;
class MenuAudio;
enum class PrizeScreenStatus {Destination,Closed,FrameLimit};
struct PrizeScreenResult {PrizeScreenStatus status;PrizeDestination destination=PrizeDestination::None;};
struct PrizeScreenOptions {
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const PrizeState&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    // Borrowed for a multi-screen reward sequence; its owner clears music on exit.
    RaceMusic* music=nullptr;
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
};
PrizeScreenResult run_prize_screen(Platform&,const std::filesystem::path&,PrizeMenu&,const PrizeScreenOptions& = {});
}
