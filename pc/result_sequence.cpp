#include "result_sequence.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
char* native_results_g_gtmain_menu_work_area=nullptr;
int native_results_g_gtmain_menu_runner_ptr=0;
GTScreenDescriptor native_results_name_entry_screen{};
char native_results_g_gtmain_menu_exit_screen_desc[28]{};
int native_results_result_update(void);
int native_results_vs_result_update(void);
int native_results_speed_test_result_update(void);
void native_results_menu_bgm_poll(void){}
void native_results_result_start_music(int);
}
namespace {thread_local turismo::ResultStep* active=nullptr;thread_local unsigned* music=nullptr;}
extern "C" {
void native_results_menu_bgm_play(int song){*music=static_cast<unsigned>(song);}
int native_results_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);return 0;}
int native_results_menu_stack_push(int screen){
    if(screen==reinterpret_cast<int>(&native_results_name_entry_screen))active->destination=turismo::ResultDestination::NameEntry;
    else if(screen==reinterpret_cast<int>(native_results_g_gtmain_menu_exit_screen_desc))active->destination=turismo::ResultDestination::Exit;
    else throw std::logic_error("Unknown result destination");
    return 0;
}
}
namespace turismo {
ResultSequence::ResultSequence(unsigned mode,unsigned mask,int rank,unsigned laps){
    bool speed=mode==3 || mode==4;
    if(mode>7 || mask>(speed?0u:mode==2?2u:3u) || rank< -1 || rank>(speed?19:(mode==0 || mode==5)?5:7) || !laps || laps>100 || (speed && laps!=1))
        throw std::invalid_argument("Invalid result sequence");
    state_.mode=static_cast<char>(mode);state_.new_record=static_cast<unsigned char>(mask);state_.rank=static_cast<short>(rank);
    state_.lap_count=static_cast<short>(laps);state_.car_yaw=0xe00;
    state_.lap_slide=state_.total_slide=state_.rank_slide=-1;
    for(auto& item:state_.items)item.flags=8;
    state_.scroll.items=state_.items;state_.scroll.count=static_cast<signed char>(laps);
    state_.scroll.rows=static_cast<signed char>(std::min(laps,3u));state_.scroll.item_height=13;state_.scroll.item_gap=2;
    native_results_g_gtmain_menu_work_area=reinterpret_cast<char*>(&state_);music=&music_;
    native_results_result_start_music(mode);
    music=nullptr;native_results_g_gtmain_menu_work_area=nullptr;
}
ResultStep ResultSequence::update(std::uint16_t pressed,std::uint16_t repeated){
    ResultStep step;if(destination_!=ResultDestination::None){step.destination=destination_;return step;}
    if(active)throw std::logic_error("Nested result sequence update");
    InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;native_results_g_gtmain_menu_work_area=reinterpret_cast<char*>(&state_);
    native_results_g_gtmain_menu_runner_ptr=reinterpret_cast<int>(&input);
    struct Reset {~Reset(){active=nullptr;native_results_g_gtmain_menu_work_area=nullptr;native_results_g_gtmain_menu_runner_ptr=0;}} reset;
    if(state_.mode==3 || state_.mode==4)native_results_speed_test_result_update();else if(state_.mode==2)native_results_vs_result_update();else native_results_result_update();
    destination_=step.destination;return step;
}
}
