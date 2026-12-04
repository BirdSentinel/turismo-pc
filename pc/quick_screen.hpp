#pragma once
#include "quick_menu.hpp"
#include "race_assets.hpp"
#include "opponents.hpp"
#include <optional>
namespace turismo {
enum class QuickScreenStatus {Command,Closed,FrameLimit};
struct QuickScreenResult {
    QuickScreenStatus status;
    QuickAction action=QuickAction::None;
};
struct QuickScreenOptions {
    bool fast=false;
    unsigned max_frames=0;
    std::optional<std::array<OpponentEntry,6>> grid;
    std::span<const std::uint8_t> records;
    std::span<const std::uint8_t> simulation_records;
    std::function<void(unsigned,unsigned,const Image&)> observe_time_records;
    std::function<void(unsigned,unsigned,const Image&)> observe_rankings;
    std::function<void(unsigned,unsigned,const Image&)> observe_grid;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const QuickMenuState&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::span<const std::uint8_t> speed_records;
    std::function<void(unsigned,unsigned,const Image&)> observe_speed_records;
};
// The caller retains the menu so child screens preserve selection and ghost state.
QuickScreenResult run_quick_screen(Platform&,const std::filesystem::path&,const RaceRequest&,QuickMenu&,const QuickScreenOptions& = {});
}
