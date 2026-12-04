#pragma once
#include "arcade.hpp"
#include "menu.hpp"
#include "../include/choice.h"
extern "C" {
#include "../src/GTOS/menu_list.h"
}
namespace turismo {
struct BattlePlayerSelection {
    ArcadeRaceSelection selection;
    int step=0,color=0,color_count=0,image_slot=0;
    short angle=0;
    ScrollMenu makers{};
    MenuList cars{};
    Choice handling{},gear{};
    std::array<ScrollMenuItem,10> maker_items{};
    struct CarItem {int flags=0;void* sprite=nullptr;int value=64;};
    std::array<CarItem,4> car_items{};
    std::array<char,16> stats{};
};
enum class BattleSelectionAction {None,Back,Ready};
struct BattleAssetRequest {unsigned player,maker,model,slot;bool initialize_stats=false;};
struct BattleSelectionStep {
    BattleSelectionAction action=BattleSelectionAction::None;
    std::vector<unsigned> sounds;
    std::vector<BattleAssetRequest> banners;
};
// Original two-player selection state machine. Asset/render adapters consume
// explicit banner requests; native state never relies on adjacent PS1 globals.
class BattleSelection {
public:
    BattleSelection(MenuRenderer&,unsigned maker_count,std::function<unsigned(unsigned,unsigned)> color_count);
    BattleSelection(const BattleSelection&)=delete;
    BattleSelection& operator=(const BattleSelection&)=delete;
    BattleSelectionStep update(const std::array<::PadState,2>&);
    BattlePlayerSelection& player(unsigned index){return players_.at(index);}
    const BattlePlayerSelection& player(unsigned index)const{return players_.at(index);}
    void resume();
    void initialize_car(unsigned player);
    void request_banner(unsigned maker,unsigned model,unsigned slot,bool initialize_stats=false);
    unsigned colors(unsigned maker,unsigned model)const;
private:
    MenuRenderer& drawing_;
    std::array<BattlePlayerSelection,2> players_{};
    std::function<unsigned(unsigned,unsigned)> color_count_;
    BattleSelectionStep* result_=nullptr;
};
}
