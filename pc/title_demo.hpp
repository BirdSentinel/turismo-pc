#pragma once
#include "game_options.hpp"
#include "race.hpp"
namespace turismo {
struct TitleDemoOptions {
    std::span<std::uint8_t> music_state;
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(std::string_view)> selected;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
};
// start_demo_west increments before lookup; the missing Demo 5 resets the cycle.
RaceAction run_title_demo(Platform&,const std::filesystem::path&,unsigned& cycle,
                          const GameOptions&,const TitleDemoOptions& = {});
}
