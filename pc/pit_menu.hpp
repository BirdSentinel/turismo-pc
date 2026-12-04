#pragma once
#include "menu.hpp"
extern "C" {
#include "../include/choice.h"
}
namespace turismo {
enum class PitAction {None,StartQualifying,StartFinal,Practice,SkipQualifying,Exit,Setup,Grid,ChangeParts,Replay,SaveReplay};
struct PitStep {PitAction action=PitAction::None;std::vector<unsigned> sounds;};
class PitMenu {
public:
    PitMenu(bool before_final,unsigned series,unsigned transmission=0);
    PitMenu(const PitMenu&)=delete;
    PitMenu& operator=(const PitMenu&)=delete;
    PitStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    void return_from_practice();
    unsigned selected()const{return static_cast<unsigned char>(scroll_.selected);}
    unsigned submenu()const{return submenu_;}
    unsigned transmission()const{return gear_;}
    bool before_final()const{return final_;}
    const ScrollMenu& scroll()const{return scroll_;}
    const Choice* choice()const;
private:
    bool final_;unsigned gear_;int submenu_=0,status_;
    ScrollMenu scroll_{};std::array<ScrollMenuItem,5> items_{};
    Choice transmission_{},start_{},exit_{};
};
}
