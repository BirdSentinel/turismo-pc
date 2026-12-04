#pragma once
#include "formats.hpp"
#include "../include/scroll_menu.h"
#include <array>
namespace turismo {
enum class LicenseMenuAction {None,Exit,Retry,ChangeTest,Replay,SaveReplay,Records};
struct LicenseMenuStep {LicenseMenuAction action=LicenseMenuAction::None;unsigned test=0;std::vector<unsigned> sounds;};
struct LicenseMenuState {
    char padding[4]{};signed char medal=-1;char slot=-1;unsigned char group=0,test=0;
    signed char result=0;char padding2[2]{};signed char next_test=0,unlocked=0,count=0;
};
class LicenseMenu {
public:
    LicenseMenu(unsigned group,unsigned test,int medal,std::span<const std::uint8_t> ranks);
    LicenseMenu(const LicenseMenu&)=delete;
    LicenseMenu& operator=(const LicenseMenu&)=delete;
    LicenseMenuStep update(unsigned pressed=0,unsigned repeated=0,bool active=true);
    void set_replay_available(bool,bool saving=true);
    const LicenseMenuState& state()const{return state_;}
    const ScrollMenu& scroll()const{return menu_;}
    unsigned music_track()const{return music_;}
    std::span<const std::uint8_t> ranks()const{return ranks_;}
    void retain_scroll_animation(const ScrollMenu& drawn){menu_.scroll_direction=drawn.scroll_direction;menu_.scroll_timer=drawn.scroll_timer;}
private:
    LicenseMenuState state_{};
    std::array<std::uint8_t,8> ranks_{};
    std::array<ScrollMenuItem,6> items_{};
    ScrollMenu menu_{};
    unsigned music_=0;
};
}
