#pragma once
#include "battle_drawing.hpp"
namespace turismo {
class SequencePlayer;
class MenuAudio;
enum class BattleScreenAction {Back,Ready,Closed,FrameLimit};
struct BattleScreenResult {BattleScreenAction action;std::array<ArcadeRaceSelection,2> players;};
struct BattleScreenOptions {
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const BattleSelection&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_sequence;
    SequencePlayer* sequence=nullptr;
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
};
// Keep this screen alive while visiting course selection; run() resumes each
// player's original choice state when the course screen returns.
class BattleScreen {
public:
    BattleScreen(Platform&,const std::filesystem::path&,unsigned maker_count=6,unsigned language=0);
    BattleScreenResult run(const BattleScreenOptions& = {});
private:
    Platform& platform_;
    std::filesystem::path data_;
    PrimitiveRenderer renderer_;
    MenuRenderer drawing_;
    ArcadeMenuAssets assets_;
    ArcadeCars cars_;
    BattleDrawing display_;
    BattleSelection selection_;
};
}
