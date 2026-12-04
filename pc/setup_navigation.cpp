#include "setup_navigation.hpp"
#include <stdexcept>
extern "C" {
#include "../include/player_pad.h"
int native_setup_navigation_tune_icon_menu_input(void*,PadState*);
int native_setup_navigation_setup_page_select(void*,PadState*);
}
namespace {thread_local turismo::SetupNavigationStep* active=nullptr;constexpr unsigned offsets[]={0,6,8},counts[]={6,2,1};}
extern "C" int native_setup_navigation_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);return 0;}
namespace turismo {
std::array<bool,9> car_setup_enabled(const CarDatabase& db,const CarSettings& car){
    std::array<bool,9> result{};for(unsigned i=0;i<9;++i)result[i]=!car_setup_values(db,car,static_cast<CarSetupKind>(i)).empty();
    auto suspension=car[40]|(unsigned(car[41])<<8);
    if(suspension){auto stage=static_cast<signed char>(db.row(33,suspension)[56]);
        // setup_load_suspension falls through stage 2 -> 1 -> 0.
        result[0]=stage==2;result[1]=stage==1 || stage==2;result[2]=result[3]=stage>=0 && stage<=2;}
    return result;
}
SetupNavigation::SetupNavigation(std::array<bool,9> availability){
    for(unsigned i=0;i<3;++i){pages_[i].count=pages_[i].select_count=counts[i];pages_[i].items=items_.data()+offsets[i];}refresh(availability);
}
void SetupNavigation::refresh(std::array<bool,9> availability){for(unsigned i=0;i<9;++i)items_[i].flags=availability[i]?0:0x20;}
bool SetupNavigation::enabled(CarSetupKind kind)const {auto i=static_cast<unsigned>(kind);if(i>=9)throw std::invalid_argument("Invalid setup category");return !(items_[i].flags&0x20);}
SetupNavigationStep SetupNavigation::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested setup navigation");SetupNavigationStep step;PadState input{};input.trig=pressed;input.rep=repeated;active=&step;
    struct Reset {~Reset(){active=nullptr;}} reset;
    if(!in_page_){auto result=native_setup_navigation_tune_icon_menu_input(&cursor_,&input);
        if(result==-2){step.sounds.push_back(2);step.action=SetupNavigationAction::Back;}
        else if(result==-1 && (pressed&0x800)){step.sounds.push_back(1);step.action=SetupNavigationAction::ChangeParts;}
        else if(result!=-1 || (pressed&0x20)){step.sounds.push_back(5);pages_[category()].selected=0;in_page_=true;}
    }else{
        auto result=native_setup_navigation_setup_page_select(&pages_[category()],&input);
        if(result==-2 || (result==-1 && !(pressed&0x800) && (pressed&0x80))){step.sounds.push_back(3);in_page_=false;}
        else if(result==-1 && (pressed&0x800)){step.sounds.push_back(1);step.action=SetupNavigationAction::ChangeParts;in_page_=false;}
        else if(result>=0){step.sounds.push_back(4);step.action=SetupNavigationAction::Open;step.kind=static_cast<CarSetupKind>(offsets[category()]+result);}
    }return step;
}
}
