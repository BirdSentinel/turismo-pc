#include "quick_menu.hpp"
#include "generated/native/quick_tables.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
QuickMenuState native_quick_g_gtmain_quick_menu_state{};
signed char* native_quick_g_gtmain_menu_runner_ptr=nullptr;
char native_quick_g_gtmain_race_grid_screen_desc[28]{},native_quick_g_gtmain_challenge_records_screen[28]{},native_quick_g_gtmain_menu_exit_screen_desc[28]{},native_quick_memcard_screen_desc[28]{};
GTScreenDescriptor native_quick_g_gtmain_course_ranking_screen{},native_quick_g_gtmain_time_records_screen{};
unsigned char native_quick_current_course=0,native_quick_g_gtmain_active_event_kind=0,native_quick_g_gtmain_ghost_visibility_flag=0;
char native_quick_g_gtmain_session_settings[16]{};
int native_quick_quick_menu_update(void);
void native_quick_menu_bgm_poll(void){}
void (*native_quick_preview_callback)(int,int,int,int,int,int,int,int)=nullptr;
void native_quick_draw_car_preview(int ot,int x,int y,int yaw,int focal,int car,int flags,int palette){
    if(native_quick_preview_callback)native_quick_preview_callback(ot,x,y,yaw,focal,car,flags,palette);
}
}
namespace {thread_local turismo::QuickStep* active=nullptr;}
extern "C" {
void native_quick_menu_play_sfx_gtmain(int id){active->sounds.push_back(id);}
void native_quick_mc_prepare_current_replay_save(int,int){active->action=turismo::QuickAction::SaveReplay;}
void native_quick_mc_prepare_ghost_load(int,int,int,int,int){active->action=turismo::QuickAction::LoadGhost;}
int native_quick_menu_stack_push(int screen){
    using turismo::QuickAction;
    if(screen==reinterpret_cast<int>(native_quick_g_gtmain_menu_exit_screen_desc)){
        const auto& state=native_quick_g_gtmain_quick_menu_state;int result=state.result;
        active->action=result<0?QuickAction::Exit:!result?QuickAction::Replay:state.kind==6?(state.has_next_session?QuickAction::NextRound:QuickAction::FinishSeries):QuickAction::Retry;
    }else if(screen==reinterpret_cast<int>(native_quick_g_gtmain_race_grid_screen_desc))active->action=QuickAction::Grid;
    else if(screen==reinterpret_cast<int>(&native_quick_g_gtmain_course_ranking_screen))active->action=QuickAction::Rankings;
    else if(screen==reinterpret_cast<int>(&native_quick_g_gtmain_time_records_screen))active->action=QuickAction::TimeRecords;
    else if(screen==reinterpret_cast<int>(native_quick_g_gtmain_challenge_records_screen))active->action=QuickAction::SpeedRecords;
    else if(screen!=reinterpret_cast<int>(native_quick_memcard_screen_desc))throw std::logic_error("Unsupported quick menu screen");
    return 0;
}
}
namespace turismo {
QuickMenu::QuickMenu(unsigned mode,bool replay,unsigned course,bool ghost,bool save_replay,bool before_race,QuickMenuOptions options):ghost_(ghost),before_race_(before_race){
    if((mode!=0 && mode!=1 && mode!=2 && mode!=3 && mode!=5 && mode!=6) || (options.simulation && mode!=1 && mode!=3 && mode!=5) || course>=(mode==5?3u:options.simulation || mode==3?21u:mode==6?3u:8u))throw std::invalid_argument("Invalid quick menu mode/course");
    if(before_race && (mode!=1 || replay))throw std::invalid_argument("Invalid Time Attack start menu");
    auto* rows=mode==5?quick_challenge_items:mode==3?(options.has_next_session?quick_championship_next_items:quick_championship_end_items):before_race?quick_start_items:mode==0?quick_single_race_items:mode==1?quick_time_attack_items:mode==2?quick_2p_vs_items:quick_hifi_items;
    auto* actions=mode==5?quick_challenge_actions:mode==3?(options.has_next_session?quick_championship_next_actions:quick_championship_end_actions):before_race?quick_start_actions:mode==0?quick_single_race_actions:mode==1?quick_time_attack_actions:mode==2?quick_2p_vs_actions:quick_hifi_actions;
    unsigned count=before_race || mode==3?3:mode==1?7:mode==2?4:5;for(unsigned i=0;i<count;++i){items_[i].flags=rows[i][0];items_[i].param=rows[i][1];actions_[i]=actions[i];}
    for(unsigned i=0;i<count;++i){
        if(!options.ghost_available && (actions_[i]==4 || actions_[i]==8))items_[i].flags|=0x40;
        if(!options.records_available && (actions_[i]==7 || actions_[i]==9))items_[i].flags|=0x40;
    }
    if(!before_race){
        for(unsigned i=0;i<count;++i){
            if((!replay && (actions_[i]==2 || actions_[i]==5)) || (!save_replay && actions_[i]==5))items_[i].flags|=0x40;
        }
    }
    menu_={static_cast<signed char>(count),0,static_cast<signed char>(count),7,items_.data(),1,15,2,1,0};
    state_.menu=&menu_;state_.actions=actions_.data();state_.can_replay=replay;state_.car_yaw=0xe00;
    state_.kind=mode==5?course:mode==3?6:options.simulation?7:mode==0?3:mode==1?4:mode==2?5:8;state_.course=static_cast<unsigned char>(course);
    state_.has_next_session=options.has_next_session;
}
QuickStep QuickMenu::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested quick menu update");QuickStep step;InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;native_quick_g_gtmain_quick_menu_state=state_;native_quick_g_gtmain_menu_runner_ptr=reinterpret_cast<signed char*>(&input);
    native_quick_g_gtmain_ghost_visibility_flag=!ghost_;
    struct Reset {~Reset(){active=nullptr;native_quick_g_gtmain_menu_runner_ptr=nullptr;}} reset;
    native_quick_quick_menu_update();state_=native_quick_g_gtmain_quick_menu_state;ghost_=native_quick_g_gtmain_ghost_visibility_flag==0;
    return step;
}
}
