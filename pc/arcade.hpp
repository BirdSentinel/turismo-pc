#pragma once
#include "platform.hpp"
#include <functional>
namespace turismo {
class MenuAudio;
struct BattleScreenOptions;
enum class ArcadeAction { Back, Closed, FrameLimit, MachineSelect, CourseSelect, Race, TwoPlayer, BonusItems, LoadGame, SaveGame, Ending };
// Value-owned handoff: no menu asset, global or callback lifetime escapes.
struct ArcadeRaceSelection {
    int mode=0,difficulty=0,maker=0,model=0,color=0,handling=0,gear=0,course=0;
};
class MemoryCardSlots;
struct ArcadeOptions {
    // The virtual cards and the game state the original memory-card screen
    // saves from and loads into; without them the screen hands off as before.
    MemoryCardSlots* memory_cards=nullptr;
    std::span<std::uint8_t> state;
    MenuAudio* audio=nullptr;
    bool fast=false;
    unsigned max_frames=0,language=0;
    std::span<const std::uint8_t> records;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,int,int,const Image&)> observe;
    std::function<void(int)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::function<void(unsigned,int,std::span<const std::int16_t>)> observe_sequence;
    std::function<void(const ArcadeRaceSelection&)> race_selected;
    std::function<void(const std::array<ArcadeRaceSelection,2>&)> battle_selected;
    const BattleScreenOptions* battle_options=nullptr;
};
ArcadeAction run_arcade(Platform&,const std::filesystem::path&,const ArcadeOptions& = {});
}
