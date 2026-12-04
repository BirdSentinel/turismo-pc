#include "race_finish.hpp"
#include <stdexcept>
extern "C" {
extern volatile int frame_rate;
CarSlot* native_finish_g_gtmain_car_slots=nullptr;
int native_finish_g_gtmain_race_order_list_head=0,native_finish_replay_mode=0;
unsigned char native_finish_g_gtmain_grid_order_map[6]{};
short native_finish_g_gtmain_total_entrant_slots=0,native_finish_phase=0,native_finish_timer=0;
unsigned short native_finish_g_gtmain_car0_finish_place=0;
unsigned char native_finish_g_gtmain_mirror_render_enable=1,native_finish_g_gtmain_session_exit_code=0;
void sort_race_standings();void arcade_finish();void time_attack_finish();
void arcade_finish_update();void time_attack_finish_update();
void battle_finish();void battle_finish_update();
void start_speed_test_goal();void special_event_finish_update();
int start_max_speed_finish_gtmain();
}
namespace {bool confirm_pressed=false;int pending_music=-1;bool pending_loop=false;}
extern "C" {
void native_finish_play_xa_track(int track,int loop){pending_music=track;pending_loop=loop!=0;}
// Replay recording is not integrated; this sequence signal has no stream to close.
void native_finish_finish_input_recording(){}
int native_finish_choice_box_update_input(){return confirm_pressed?0:-1;}
void native_finish_record_player_positions(){native_finish_g_gtmain_car0_finish_place=native_finish_g_gtmain_car_slots[0].race_place;}
}
namespace turismo {
RaceFinish::RaceFinish(int rate,bool time_attack,bool battle,unsigned speed_test):rate_(rate),time_attack_(time_attack),battle_(battle),speed_test_(speed_test){
    if(rate!=30 && rate!=60)throw std::invalid_argument("Invalid finish frame rate");
    if(speed_test>2 || (speed_test && battle))throw std::invalid_argument("Invalid speed-test finish mode");
}
void RaceFinish::sort(std::span<CarSlot> cars){
    if(cars.empty() || cars.size()>6)throw std::invalid_argument("Invalid finish entrant count");
    for(auto& car:cars)if(car.entry<0 || car.entry>=6)throw std::invalid_argument("Invalid finish entry");
    native_finish_g_gtmain_car_slots=cars.data();native_finish_g_gtmain_total_entrant_slots=static_cast<short>(cars.size());
    sort_race_standings();count_=static_cast<unsigned>(cars.size());
    auto* car=reinterpret_cast<CarSlot*>(native_finish_g_gtmain_race_order_list_head);
    for(unsigned i=0;i<count_;++i){if(!car || car<cars.data() || car>=cars.data()+cars.size())throw std::runtime_error("Invalid original finish list");
        order_[i]=static_cast<unsigned>(car-cars.data());car=car->race_next;}
    native_finish_g_gtmain_car_slots=nullptr;
}
void RaceFinish::start(std::span<CarSlot> cars){
    if(active() && !battle_)return;
    sort(cars);frame_rate=rate_;native_finish_g_gtmain_car_slots=cars.data();
    native_finish_g_gtmain_mirror_render_enable=mirror_;
    if(speed_test_==2)start_max_speed_finish_gtmain();else if(speed_test_)start_speed_test_goal();else if(battle_)battle_finish();else if(time_attack_)time_attack_finish();else arcade_finish();
    phase_=native_finish_phase;timer_=native_finish_timer;
    mirror_=native_finish_g_gtmain_mirror_render_enable!=0;
    native_finish_g_gtmain_car_slots=nullptr;
    // race_finish.c wraps Arcade/TT/Battle/championship finish with the
    // one-shot winner/loser fanfare. Speed tests do not request that fanfare.
    if(!speed_test_){music_=cars[0].race_place==0?12:13;music_loop_=false;++music_revision_;}
}
void RaceFinish::update(std::span<CarSlot> cars,bool confirm){
    if(!active() || complete())return;
    sort(cars);frame_rate=rate_;confirm_pressed=confirm;pending_music=-1;
    native_finish_phase=phase_;native_finish_timer=timer_;native_finish_g_gtmain_session_exit_code=exit_;
    native_finish_g_gtmain_mirror_render_enable=mirror_;
    native_finish_g_gtmain_car0_finish_place=cars[0].race_place;
    if(speed_test_)special_event_finish_update();else if(battle_)battle_finish_update();else if(time_attack_)time_attack_finish_update();else arcade_finish_update();
    phase_=native_finish_phase;timer_=native_finish_timer;exit_=native_finish_g_gtmain_session_exit_code;
    mirror_=native_finish_g_gtmain_mirror_render_enable!=0;
    if(pending_music>=0){music_=pending_music;music_loop_=pending_loop;++music_revision_;}
}
}
