#include "race_pause.hpp"
#include <algorithm>
extern "C" {
#include "../include/player_pad.h"
char native_pause_pause_selected_idx=0,native_pause_pause_item_count=2,native_pause_pause_active=0;
unsigned char native_pause_items[]={1,3,0};
unsigned char native_pause_time_attack_items[]={1,7,3,0};
unsigned char native_pause_qualifying_items[]={1,6,3,0};
unsigned char native_pause_practice_qualifying_items[]={1,2,4,6,3,0};
unsigned char native_pause_practice_final_items[]={1,2,5,3,0};
unsigned char* native_pause_pause_active_list_ptr=native_pause_items;
unsigned char native_pause_ghost_visibility_flag=0;
int native_pause_replay_mode=0,native_pause_session_exit_code=0,native_pause_us_active_event_kind=0;
PlayerPad native_pause_p1_pad_state{};
alignas(PlayerPad) char native_pause_p2_pad_state[sizeof(PlayerPad)]{};
void native_update_pause_menu(void);
// A keyboard remains available even when no gamepad is connected.
int native_pause_check_pads(void){return 1;}
}
namespace {thread_local std::vector<unsigned>* sounds=nullptr;}
extern "C" int native_pause_sfx(int id){sounds->push_back(id);return 0;}
namespace turismo {
bool RacePause::pause_for_disconnect(){
    if(active_ || exiting_ || skipping_qualifying_ || returning_to_pit_ || starting_stage_)return false;
    active_=true;selected_=0;return true;
}
std::vector<unsigned> RacePause::update(const PadState& input,bool enabled){
    return update_pads({input,PadState{}},enabled,false);
}
std::vector<unsigned> RacePause::update_two(const std::array<PadState,2>& input,bool enabled){
    return update_pads(input,enabled,true);
}
std::vector<unsigned> RacePause::update_pads(const std::array<PadState,2>& inputs,bool enabled,bool battle){
    for(unsigned player=0;player<2;++player){const auto& input=inputs[player];
    std::uint16_t buttons=input.buttons;
    if(input.left_y<64)buttons|=Up;if(input.left_y>192)buttons|=Down;
    auto& pad=player?reinterpret_cast<PlayerPad*>(native_pause_p2_pad_state)->raw:native_pause_p1_pad_state.raw;
    pad.trig=buttons&~previous_[player];pad.rep=0;previous_[player]=buttons;
    // Original init_player_pads selects 15-frame delay and 5-frame repeat.
    for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& repeat=repeat_[player][i];if(!(buttons&bit)){repeat=0;continue;}
        if(++repeat==15)pad.rep|=bit;
        else if(repeat==20){repeat=15;pad.rep|=bit;}}
    }
    std::vector<unsigned> result;if(!enabled)return result;
    native_pause_us_active_event_kind=battle?2:0;
    native_pause_pause_active=active_;native_pause_pause_selected_idx=static_cast<char>(selected_);native_pause_session_exit_code=0;
    native_pause_pause_active_list_ptr=qualifying_?native_pause_qualifying_items:ghost_menu_?native_pause_time_attack_items:native_pause_items;
    native_pause_pause_item_count=ghost_menu_ || qualifying_?3:2;
    if(practice_==PracticePauseMode::BeforeQualifying){native_pause_pause_active_list_ptr=native_pause_practice_qualifying_items;native_pause_pause_item_count=5;}
    if(practice_==PracticePauseMode::BeforeFinal){native_pause_pause_active_list_ptr=native_pause_practice_final_items;native_pause_pause_item_count=4;}
    if(options_menu_){
        // Same list with Options inserted before its last entry.
        unsigned count=static_cast<unsigned char>(native_pause_pause_item_count);
        std::copy_n(native_pause_pause_active_list_ptr,count,list_.begin());
        list_[count]=list_[count-1];list_[count-1]=options_item;list_[count+1]=0;
        native_pause_pause_active_list_ptr=list_.data();native_pause_pause_item_count=static_cast<char>(count+1);
    }
    native_pause_ghost_visibility_flag=!ghost_visible_;
    // The original update has no Options row: an unknown row only plays
    // the confirm sound, so detect its confirmation the same way it does.
    auto& p1=native_pause_p1_pad_state.raw;auto& p2=reinterpret_cast<PlayerPad*>(native_pause_p2_pad_state)->raw;
    std::uint16_t trig=p1.trig|(battle?p2.trig:0),moves=(p1.trig|p1.rep|(battle?p2.trig|p2.rep:0))&0x50;
    bool confirm=active_ && !(trig&Start) && !moves && (trig&0x6000);
    sounds=&result;native_update_pause_menu();sounds=nullptr;
    opening_options_=options_menu_ && confirm && native_pause_pause_active_list_ptr[static_cast<unsigned char>(native_pause_pause_selected_idx)]==options_item;
    active_=native_pause_pause_active!=0;selected_=static_cast<unsigned char>(native_pause_pause_selected_idx);
    ghost_visible_=native_pause_ghost_visibility_flag==0;
    exiting_=native_pause_session_exit_code==4;skipping_qualifying_=native_pause_session_exit_code==7;
    returning_to_pit_=native_pause_session_exit_code==5;starting_stage_=native_pause_session_exit_code==1;return result;
}
}
