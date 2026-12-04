#pragma once
extern "C" {
#include "generated/native/quick_menu_native.h"
}
#include <array>
#include <cstdint>
#include <vector>
namespace turismo {
enum class QuickAction {None,Exit,Retry,Replay,Grid,Rankings,SaveReplay,LoadGhost,TimeRecords,NextRound,FinishSeries,SpeedRecords};
struct QuickMenuOptions {bool simulation=false,ghost_available=true,records_available=true,has_next_session=false;};
struct QuickStep {QuickAction action=QuickAction::None;std::vector<unsigned> sounds;};
class QuickMenu {
public:
    QuickMenu(unsigned mode,bool can_replay,unsigned course,bool ghost_visible=true,bool can_save_replay=true,bool before_race=false,QuickMenuOptions options={});
    QuickMenu(const QuickMenu&)=delete;
    QuickMenu& operator=(const QuickMenu&)=delete;
    QuickStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    const QuickMenuState& state() const{return state_;}
    bool ghost_visible() const{return ghost_;}
    bool before_race() const{return before_race_;}
private:
    QuickMenuState state_{};
    ScrollMenu menu_{};
    std::array<ScrollMenuItem,7> items_{};
    std::array<char,8> actions_{};
    bool ghost_;
    bool before_race_;
};
}
