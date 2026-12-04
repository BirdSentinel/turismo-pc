#pragma once
#include "pit_drawing.hpp"
#include "platform.hpp"
#include "pit_entries.hpp"
#include <optional>
namespace turismo {
class MenuAudio;
class RaceMusic;
enum class PitScreenStatus {Command,Closed,FrameLimit};
struct PitScreenResult {PitScreenStatus status;PitAction action=PitAction::None;};
struct PitScreenOptions {
    MenuAudio* shared_audio=nullptr;
    RaceMusic* shared_music=nullptr;
    std::function<void(unsigned)> play_sound;
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const PitMenu&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::optional<std::array<PitEntry,6>> entries;
    std::function<void(unsigned,const Image&)> observe_entries;
    bool replay_available=false,save_replay_available=false;
};
PitScreenResult run_pit_screen(Platform&,const std::filesystem::path&,PitMenu&,std::string_view car,std::string_view course,const PitScreenOptions& = {});
}
