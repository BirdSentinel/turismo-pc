#include "parts_navigation.hpp"
#include <stdexcept>
extern "C" {
#include "../include/player_pad.h"
int native_parts_navigation_tune_icon_menu_input(void*,PadState*);
int native_parts_navigation_setup_page_select(void*,PadState*);
}
namespace {
thread_local turismo::PartsNavigationStep* active=nullptr;
constexpr unsigned offsets[]={0,6,9,13},counts[]={6,3,4,2};
constexpr unsigned types[]={34,16,17,33,31,32,20,35,27,23,22,18,29,26,24};
}
extern "C" int native_parts_navigation_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);return 0;}
namespace turismo {
PartsNavigation::PartsNavigation(){for(unsigned i=0;i<4;++i){pages_[i].count=pages_[i].select_count=counts[i];pages_[i].items=items_.data()+offsets[i];}}
unsigned PartsNavigation::category()const{return types[offsets[group()]+selected()];}
PartsNavigationStep PartsNavigation::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested parts navigation");PartsNavigationStep step;PadState input{};input.trig=pressed;input.rep=repeated;active=&step;
    struct Reset {~Reset(){active=nullptr;}} reset;
    // tune_part_summary_input's US icon/page branches. Even an unavailable
    // category opens its stage list; that list owns the disabled-item flags.
    if(!in_page_){auto result=native_parts_navigation_tune_icon_menu_input(&cursor_,&input);
        if(result==-2){step.sounds.push_back(2);step.action=PartsNavigationAction::Back;}
        else if(result==-1 && (pressed&0x400)){step.sounds.push_back(1);step.action=PartsNavigationAction::Setup;}
        else if(result!=-1 || (pressed&0x20)){step.sounds.push_back(5);pages_[group()].selected=0;in_page_=true;}
    }else{
        auto result=native_parts_navigation_setup_page_select(&pages_[group()],&input);
        if(result==-2 || (result==-1 && !(pressed&0x400) && (pressed&0x80))){step.sounds.push_back(3);in_page_=false;}
        else if(result==-1 && (pressed&0x400)){step.sounds.push_back(1);step.action=PartsNavigationAction::Setup;in_page_=false;}
        else if(result>=0){step.sounds.push_back(4);step.action=PartsNavigationAction::Open;step.category=types[offsets[group()]+result];}
    }
    return step;
}
}
