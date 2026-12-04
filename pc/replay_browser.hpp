#pragma once
#include "replay_file.hpp"
#include "battle_replay_file.hpp"
namespace turismo {
class MenuAudio;
class RaceMusic;
enum class ReplayBrowserAction {Back,Closed,Saved,Loaded,FrameLimit};
struct ReplayBrowserResult {
    ReplayBrowserAction action;
    std::optional<RaceReplay> replay;
    std::filesystem::path path;
    std::optional<BattleReplay> battle;
};
struct ReplayBrowserOptions {
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    bool fast=false;
    unsigned max_frames=0;
    std::optional<unsigned> ghost_course;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,unsigned,bool,const Image&)> observe;
    bool simulation_ghost=false;
    RaceMusic* music=nullptr;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
};
// Non-null recording selects save mode; null selects load mode.
ReplayBrowserResult run_replay_browser(Platform&,const std::filesystem::path& data,const std::filesystem::path& directory,
    const RaceReplay* recording=nullptr,const ReplayBrowserOptions& = {});
ReplayBrowserResult run_battle_replay_browser(Platform&,const std::filesystem::path& data,const std::filesystem::path& directory,
    const BattleReplay&,const ReplayBrowserOptions& = {});
}
