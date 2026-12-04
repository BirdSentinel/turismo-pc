#include "pit_menu.hpp"
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
char* native_pit_input_ptr=nullptr;
ScrollMenu native_pit_scroll{};
int native_pit_submenu=0,native_pit_status=0;
Choice native_pit_transmission{},native_pit_start{},native_pit_exit{};
char native_pit_exit_screen[28]{},native_pit_setup_screen[28]{},native_pit_grid_screen[28]{};
int native_pit_input();
void native_pit_menu_bgm_poll(){}
void native_pit_menu_set_fade_speed(int){}
}
namespace {thread_local turismo::PitStep* active=nullptr;thread_local unsigned* gear=nullptr;thread_local bool active_before_final=false;}
extern "C" {
void native_pit_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);}
void native_pit_play_sfx_pan_west(int sound,int,int,int){active->sounds.push_back(sound);}
void native_pit_apply_player_transmission(int value){*gear=value;}
int native_pit_menu_stack_push(int screen){
    using turismo::PitAction;
    if(screen==reinterpret_cast<int>(native_pit_setup_screen))active->action=PitAction::Setup;
    else if(screen==reinterpret_cast<int>(native_pit_grid_screen))active->action=PitAction::Grid;
    else if(screen==reinterpret_cast<int>(native_pit_exit_screen)){
        if(static_cast<signed char>(native_pit_status)==-1)active->action=active_before_final?PitAction::Exit:PitAction::SkipQualifying;
        else active->action=active_before_final?PitAction::StartFinal:PitAction::StartQualifying;
    }else throw std::logic_error("Unknown pit menu destination");return 0;
}
}
namespace turismo {
PitMenu::PitMenu(bool final,unsigned series,unsigned transmission):final_(final),gear_(transmission),status_(final?1:0){
    if(series>=22 || transmission>1)throw std::invalid_argument("Invalid pit menu selection");
    constexpr unsigned params[]={4,0,11,23,22};for(unsigned i=0;i<5;++i){items_[i].flags=12;items_[i].param=params[i];}
    if(series==4)items_[2].flags|=0x40;
    scroll_={5,0,5,6,items_.data(),1,13,5,1,0};
}
const Choice* PitMenu::choice()const{return submenu_==1?&start_:submenu_==4?&exit_:(submenu_==2 || submenu_==3)?&transmission_:nullptr;}
void PitMenu::return_from_practice(){
    // tune_pit_init runs again after leaving the live test run.
    submenu_=0;status_=final_?1:0;scroll_.selected=scroll_.previous=scroll_.scroll_direction=0;
}
PitStep PitMenu::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested pit menu");PitStep step;InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;gear=&gear_;active_before_final=final_;native_pit_input_ptr=reinterpret_cast<char*>(&input);
    native_pit_scroll=scroll_;native_pit_submenu=submenu_;native_pit_status=status_;native_pit_transmission=transmission_;native_pit_start=start_;native_pit_exit=exit_;
    struct Reset {~Reset(){active=nullptr;gear=nullptr;native_pit_input_ptr=nullptr;native_pit_scroll.items=nullptr;}} reset;
    auto result=native_pit_input();if(result==1)step.action=PitAction::Practice;
    scroll_=native_pit_scroll;submenu_=native_pit_submenu;status_=native_pit_status;
    transmission_=native_pit_transmission;start_=native_pit_start;exit_=native_pit_exit;
    // The original choice drawing consumes one slide frame after input.
    Choice* current=submenu_==1?&start_:submenu_==4?&exit_:(submenu_==2 || submenu_==3)?&transmission_:nullptr;
    if(current && current->countdown>0)--current->countdown;
    return step;
}
}
