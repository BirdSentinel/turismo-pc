#include "license_result.hpp"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/machine_get.h"
#include "../include/menu_input.h"
alignas(4) char native_lic_result_g_gtmain_quick_menu_state[96]{};
char* native_lic_result_g_gtmain_loc_string_block=nullptr;
char* native_lic_result_g_gtmain_menu_runner_ptr=nullptr;
char native_lic_result_g_gtmain_license_session_screen[28]{},native_lic_result_g_gtmain_license_name_entry_screen[28]{};
GTScreenDescriptor native_lic_result_g_gtmain_license_award_screen{},native_lic_result_machine_get_screen{};
int native_lic_result_license_result_init();int native_lic_result_license_result_update();
int native_lic_result_license_acquired_init();int native_lic_result_license_acquired_update();
void native_champion_init(turismo::ChampionPose*);
void native_champion_update(turismo::ChampionPose*,int);
void native_lic_result_pad_info_act_gtos_alias(turismo::ChampionPose* pose){native_champion_init(pose);}
void native_lic_result_spin_object_update(turismo::ChampionPose* pose,int spin){native_champion_update(pose,spin);}
void native_lic_result_menu_bgm_poll(){}
void native_lic_result_menu_bgm_stop(){}
}
namespace {thread_local turismo::LicenseResultStep* active_step=nullptr;thread_local unsigned* music=nullptr;}
extern "C" {
void native_lic_result_menu_bgm_play(int track){*music=track;}
void native_lic_result_menu_play_sfx_gtmain(int sound){active_step->sounds.push_back(sound);}
void native_lic_result_step_title_animation(){
    auto* state=reinterpret_cast<turismo::LicenseResultState*>(native_lic_result_g_gtmain_quick_menu_state);
    if(state->title_countdown>0)--state->title_countdown;state->title_parity=(state->title_parity+1)&1;
}
int native_lic_result_menu_stack_push(void* screen){
    using D=turismo::LicenseResultDestination;
    if(screen==native_lic_result_g_gtmain_license_session_screen)active_step->destination=D::Session;
    else if(screen==native_lic_result_g_gtmain_license_name_entry_screen)active_step->destination=D::NameEntry;
    else if(screen==&native_lic_result_g_gtmain_license_award_screen)active_step->destination=D::LicenseAward;
    else if(screen==&native_lic_result_machine_get_screen)active_step->destination=D::CarAward;
    else throw std::logic_error("Unknown license result destination");return 0;
}
}
namespace turismo {
static_assert(offsetof(LicenseResultState,timer)==38 && offsetof(LicenseResultState,title_parity)==44 && offsetof(LicenseResultState,title_countdown)==46 && offsetof(LicenseResultState,pose)==60 && sizeof(LicenseResultState)==84);
LicenseResultMenu::LicenseResultMenu(const std::filesystem::path& data,int medal,int slot,unsigned group,unsigned test,unsigned flags):messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)){
    if(medal< -1 || medal>3 || slot< -1 || slot>7 || group>2 || test>7 || flags>7)throw std::invalid_argument("Invalid license result menu");
    for(unsigned at:{0x8b1u,0x8c9u,0x8e3u,0x8feu})if(at>=messages_.size() || std::find(messages_.begin()+at,messages_.end(),0)==messages_.end())throw std::invalid_argument("Invalid license result labels");
    state_.medal=medal;state_.slot=slot;state_.group=group;state_.test=test;state_.flags=flags;
    if(medal<=0){destination_=LicenseResultDestination::Session;return;}
    std::memcpy(native_lic_result_g_gtmain_quick_menu_state,&state_,sizeof(state_));native_lic_result_g_gtmain_loc_string_block=reinterpret_cast<char*>(messages_.data());music=&music_;
    native_lic_result_license_result_init();std::memcpy(&state_,native_lic_result_g_gtmain_quick_menu_state,sizeof(state_));
    native_lic_result_g_gtmain_loc_string_block=nullptr;music=nullptr;
}
LicenseResultStep LicenseResultMenu::update(unsigned pressed,bool active){
    LicenseResultStep step;if(destination_!=LicenseResultDestination::None){step.destination=destination_;return step;}
    InputState input{};input.active=active;input.pressed=pressed;
    std::memcpy(native_lic_result_g_gtmain_quick_menu_state,&state_,sizeof(state_));native_lic_result_g_gtmain_menu_runner_ptr=reinterpret_cast<char*>(&input);active_step=&step;
    if(acquired_)native_lic_result_license_acquired_update();else native_lic_result_license_result_update();std::memcpy(&state_,native_lic_result_g_gtmain_quick_menu_state,sizeof(state_));active_step=nullptr;native_lic_result_g_gtmain_menu_runner_ptr=nullptr;
    destination_=step.destination;return step;
}
void LicenseResultMenu::begin_license_award(){
    if(!(state_.flags&1) || state_.medal<=0 || acquired_)throw std::logic_error("Invalid license-acquired transition");
    std::memcpy(native_lic_result_g_gtmain_quick_menu_state,&state_,sizeof(state_));music=&music_;
    native_lic_result_license_acquired_init();std::memcpy(&state_,native_lic_result_g_gtmain_quick_menu_state,sizeof(state_));music=nullptr;
    acquired_=true;destination_=LicenseResultDestination::None;
}
}
