#include "license_menu.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
#include "../include/gt_screen_descriptor.h"
turismo::LicenseMenuState native_lic_menu_g_gtmain_quick_menu_state{};
ScrollMenu native_lic_menu_g_gtmain_license_session_menu{};
int native_lic_menu_g_gtmain_menu_runner_ptr=0,native_lic_menu_g_gtmain_active_series_or_license_class=0;
char native_lic_menu_g_gtmain_license_records_screen[28]{},native_lic_menu_g_gtmain_menu_exit_screen_desc[28]{};
GTScreenDescriptor native_lic_menu_memcard_screen{};
signed char native_lic_menu_g_gtmain_license_award_status=0,native_lic_menu_g_gtmain_license_current_test_idx=0,native_lic_menu_g_gtmain_license_next_test_idx=0,native_lic_menu_g_gtmain_license_unlocked_count=0,native_lic_menu_g_gtmain_quick_menu_show_car_flag=0;
// Opaque upload token: the controller never reads pixels; the view owns VRAM.
char native_lic_menu_k_gtmain_license_tier_icon_tim[1]{};
int native_lic_menu_license_menu_init(),native_lic_menu_license_menu_update();
void native_lic_menu_menu_bgm_poll(){}
void native_lic_menu_menu_bgm_stop(){}
void native_lic_menu_kanji_enable(){}
// Rendering/upload belongs to the SDL menu view, not the input controller.
void native_lic_menu_tim_upload_image(void*,int,int,int,int,int){}
void native_lic_menu_draw_car_preview(int,int,int,int,int,int,int,int){}
int native_lic_menu_license_group_test_count(){return 8;}
}
namespace {thread_local turismo::LicenseMenuStep* step=nullptr;thread_local unsigned* music=nullptr;thread_local std::uint8_t* active_ranks=nullptr;}
extern "C" {
unsigned char* native_lic_menu_license_group_ranks(){return active_ranks;}
void native_lic_menu_menu_bgm_play(int track){*music=track;}
void native_lic_menu_menu_play_sfx_gtmain(int sound){step->sounds.push_back(sound);}
void native_lic_menu_mc_prepare_current_replay_save(int,int){step->action=turismo::LicenseMenuAction::SaveReplay;}
int native_lic_menu_menu_stack_push(void* screen){
    using A=turismo::LicenseMenuAction;
    if(screen==native_lic_menu_g_gtmain_menu_exit_screen_desc){
        switch(native_lic_menu_g_gtmain_quick_menu_state.result){case -1:step->action=A::Exit;break;case 0:step->action=A::Replay;break;case 1:step->action=A::Retry;break;case 2:step->action=A::ChangeTest;break;default:throw std::logic_error("Unknown license menu result");}
    }else if(screen==native_lic_menu_g_gtmain_license_records_screen)step->action=A::Records;
    else if(screen!=&native_lic_menu_memcard_screen || step->action!=A::SaveReplay)throw std::logic_error("Unknown license menu screen");
    return 0;
}
}
namespace turismo {
static_assert(sizeof(void*)==4 && offsetof(LicenseMenuState,result)==8 && offsetof(LicenseMenuState,next_test)==11 && offsetof(LicenseMenuState,count)==13);
LicenseMenu::LicenseMenu(unsigned group,unsigned test,int medal,std::span<const std::uint8_t> medals){
    if(group>2 || test>7 || medal< -1 || medal>3 || medals.size()!=8 || std::any_of(medals.begin(),medals.end(),[](auto n){return n>3;}))throw std::invalid_argument("Invalid license session menu");
    state_.group=group;state_.test=test;state_.medal=medal;std::copy(medals.begin(),medals.end(),ranks_.begin());
    constexpr unsigned flags[]={0x000c,0x040c,0x0008,0x050d,0x170c,0x160c};
    for(unsigned i=0;i<6;++i){items_[i].flags=flags[i]&255;items_[i].param=flags[i]>>8;}
    menu_={6,0,6,13,items_.data(),1,13,5,1,0,0,0};
    native_lic_menu_g_gtmain_license_session_menu=menu_;native_lic_menu_g_gtmain_license_award_status=medal;native_lic_menu_g_gtmain_license_current_test_idx=test;
    active_ranks=ranks_.data();music=&music_;
    native_lic_menu_license_menu_init();
    music=nullptr;active_ranks=nullptr;menu_=native_lic_menu_g_gtmain_license_session_menu;
    state_.next_test=native_lic_menu_g_gtmain_license_next_test_idx;state_.unlocked=native_lic_menu_g_gtmain_license_unlocked_count;state_.count=native_lic_menu_g_gtmain_quick_menu_show_car_flag;
    native_lic_menu_g_gtmain_license_session_menu.items=nullptr;
}
void LicenseMenu::set_replay_available(bool available,bool saving){
    for(unsigned i:{0u,3u}){if(available && (i==0 || saving))items_[i].flags&=~0x40;else items_[i].flags|=0x40;}
    if(!available && (menu_.selected==0 || menu_.selected==3)){menu_.selected=menu_.previous=1;menu_.scroll_direction=menu_.scroll_timer=0;}
}
LicenseMenuStep LicenseMenu::update(unsigned pressed,unsigned repeated,bool enabled){
    if(step)throw std::logic_error("Nested license menu update");LicenseMenuStep result;InputState input{};input.active=enabled;input.pressed=pressed;input.repeated=repeated;
    native_lic_menu_g_gtmain_menu_runner_ptr=reinterpret_cast<int>(&input);native_lic_menu_g_gtmain_quick_menu_state=state_;native_lic_menu_g_gtmain_license_session_menu=menu_;
    native_lic_menu_g_gtmain_active_series_or_license_class=state_.group|(state_.test<<8);step=&result;
    struct Reset{~Reset(){step=nullptr;native_lic_menu_g_gtmain_menu_runner_ptr=0;native_lic_menu_g_gtmain_license_session_menu.items=nullptr;}}reset;
    native_lic_menu_license_menu_update();state_=native_lic_menu_g_gtmain_quick_menu_state;menu_=native_lic_menu_g_gtmain_license_session_menu;
    result.test=(unsigned(native_lic_menu_g_gtmain_active_series_or_license_class)>>8)&255;
    return result;
}
}
