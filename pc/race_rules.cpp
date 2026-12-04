#include "race_rules.hpp"
#include "championship.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include "../src/GTMAIN/race_setup.h"
extern "C" {
extern unsigned char g_gtmain_event_race_params_tbl[2816];
extern char native_drive_aids[5][24];
extern const unsigned char native_ai_drive_source[4][10];
extern unsigned char g_gtmain_front_tire_grip_mult[4],g_gtmain_rear_tire_grip_mult[12],g_gtmain_boost_and_tire_tune_bytes[16];
extern int g_gtmain_ai_handicap_global_scale;
int g_gtmain_ai_lead_slowdown_max_q12=0,g_gtmain_ai_lead_slowdown_start_gap=0,g_gtmain_ai_lead_slowdown_peak_gap=0;
int g_gtmain_ai_trail_boost_max_q12=0,g_gtmain_ai_trail_boost_start_gap=0,g_gtmain_ai_trail_boost_peak_gap=0;
int g_gtmain_ai_base_handicap_q12=4096;
int* native_catchup_length_ptr=nullptr;
void ai_update_catchup(CarPhys*,CarPhys*);
unsigned char g_gtmain_catchup_boost_cfg[3]{};
int g_gtmain_catchup_boost_max_q12=0,g_gtmain_catchup_boost_start_gap=0,g_gtmain_catchup_boost_peak_gap=0;
void set_catchup_boost_level(int);
void set_tire_temperature_level(int);
void battle_apply_catchup(CarPhys*,CarPhys*,int,int);
void car_progress_diff(CarPhys*,CarPhys*,int*,int*);
void native_init_tire_temperature();
extern int g_gtmain_tire_temp_max,g_gtmain_tire_hot_grip_loss_q12,g_gtmain_tire_pit_grip_thresh_q12,g_gtmain_tire_temp_cold_min,g_gtmain_tire_temp_warn_thresh,g_gtmain_tire_warn_grip_loss_q12;
extern unsigned short g_gtmain_tire_cold_grip_loss_q12[2];
}
namespace turismo {
static_assert(offsetof(CarPhys,lap)==0x38 && offsetof(CarPhys,flags_3a)==0x3a && offsetof(CarPhys,course_dist)==0x70c);
namespace {
int* tire_limits[]={&g_gtmain_tire_temp_max,&g_gtmain_tire_hot_grip_loss_q12,&g_gtmain_tire_pit_grip_thresh_q12,&g_gtmain_tire_temp_cold_min,&g_gtmain_tire_temp_warn_thresh,&g_gtmain_tire_warn_grip_loss_q12};
void apply(const std::array<unsigned char,32>& p){
    std::copy_n(p.begin(),4,g_gtmain_front_tire_grip_mult);
    std::copy_n(p.begin()+4,12,g_gtmain_rear_tire_grip_mult);
    std::copy_n(p.begin()+16,16,g_gtmain_boost_and_tire_tune_bytes);
    // physics_init_tables derives per-drivetrain AI control values after
    // load_race_params installs this event's cornering/braking multipliers.
    static_assert(sizeof(AiDriveSrc)==10 && sizeof(AiDriveParams)==24);
    constexpr unsigned drivetrain_groups[]={0,1,1,2,3};
    for(unsigned car_type=0;car_type<5;++car_type){
        const auto group=drivetrain_groups[car_type];AiDriveSrc source{};AiDriveParams target{};
        std::memcpy(&source,native_ai_drive_source[group],sizeof(source));
        target.steer_gain=(source.steer_gain<<12)/100;
        target.lookahead_from=source.lookahead_from<<16;target.lookahead_to=source.lookahead_to<<16;
        target.lookahead_rate=0x1000000LL/(source.lookahead_rate*2276);
        target.brake_grip=(source.brake_grip<<12)/100;
        target.corner_speed_gain=(source.corner_speed_gain<<12)/100;
        target.corner_speed_offset=(source.corner_speed_offset-100)*1138;
        target.oversteer_throttle_cut=(source.oversteer_throttle_cut<<12)/100;
        target.oversteer_brake=(source.oversteer_brake<<12)/100;
        if(p[17]==0){target.corner_speed_gain=target.corner_speed_gain*p[8+group]/100;target.corner_speed_offset=target.corner_speed_offset*p[8+group]/100;}
        else target.corner_speed_offset+=(int(p[8+group])-100)*1138;
        target.brake_grip=target.brake_grip*p[12+group]/100;
        std::memcpy(native_drive_aids[car_type],&target,sizeof(target));
    }
    native_init_tire_temperature();
}
}
RaceRules::RaceRules(unsigned difficulty,unsigned course,bool single,bool arcade):previous_scale_(g_gtmain_ai_handicap_global_scale),enabled_(single){
    if(difficulty>2 || course>(arcade?7u:20u) || (!arcade && single))throw std::invalid_argument("Unsupported race difficulty/course/rules");
    std::memcpy(previous_aids_.data(),native_drive_aids,previous_aids_.size());
    std::copy_n(g_gtmain_front_tire_grip_mult,4,previous_.begin());
    std::copy_n(g_gtmain_rear_tire_grip_mult,12,previous_.begin()+4);
    std::copy_n(g_gtmain_boost_and_tire_tune_bytes,16,previous_.begin()+16);
    for(unsigned i=0;i<6;++i)previous_tires_[i]=*tire_limits[i];
    for(unsigned i=0;i<2;++i)previous_tires_[6+i]=g_gtmain_tire_cold_grip_loss_q12[i];
    // current_race_param_index: Arcade rows 64 + difficulty*8 + ranking course.
    if(single)std::copy_n(g_gtmain_event_race_params_tbl+(64+difficulty*8+course)*32,32,parameters_.begin());
    else {std::fill_n(parameters_.begin(),17,100);parameters_[17]=1;}
    apply(parameters_);
    // apply_game_mode_settings: all US Arcade modes use 125 percent.
    g_gtmain_ai_handicap_global_scale=arcade?5120:4096;
}
RaceRules::~RaceRules(){apply(previous_);g_gtmain_ai_handicap_global_scale=previous_scale_;
    std::memcpy(native_drive_aids,previous_aids_.data(),previous_aids_.size());
    for(unsigned i=0;i<6;++i)*tire_limits[i]=previous_tires_[i];
    for(unsigned i=0;i<2;++i)g_gtmain_tire_cold_grip_loss_q12[i]=static_cast<unsigned short>(previous_tires_[6+i]);
}
RaceRules::RaceRules(ChampionshipRuleSelection selection):RaceRules(0,0,false,false){
    auto index=championship_parameter_index(selection.series,selection.round);
    std::copy_n(g_gtmain_event_race_params_tbl+index*32,32,parameters_.begin());
    enabled_=true;apply(parameters_);
}
void RaceRules::configure_battle(unsigned handicap,unsigned tire_damage){
    if(handicap>2 || tire_damage>2 || enabled_)throw std::invalid_argument("Invalid Battle tuning");
    battle_handicap_=handicap;
    set_tire_temperature_level(tire_damage);
    native_init_tire_temperature();
    std::copy_n(g_gtmain_boost_and_tire_tune_bytes+9,7,parameters_.begin()+25);
}
void RaceRules::update_battle(std::span<CarSlot,2> cars,int lap_length){
    if(lap_length<=0)throw std::invalid_argument("Invalid Battle lap length");
    // US battle_update_catchup uses both players, without the AI finish gate.
    set_catchup_boost_level(battle_handicap_);
    g_gtmain_catchup_boost_max_q12=(g_gtmain_catchup_boost_cfg[0]*4096)/100;
    g_gtmain_catchup_boost_start_gap=g_gtmain_catchup_boost_cfg[1]*65536;
    g_gtmain_catchup_boost_peak_gap=g_gtmain_catchup_boost_cfg[2]*65536;
    if(!g_gtmain_catchup_boost_max_q12)return;
    int laps,progress;native_catchup_length_ptr=&lap_length;
    car_progress_diff(&cars[0].phys,&cars[1].phys,&laps,&progress);
    native_catchup_length_ptr=nullptr;
    battle_apply_catchup(&cars[0].phys,&cars[1].phys,laps,progress);
    battle_apply_catchup(&cars[1].phys,&cars[0].phys,-laps,-progress);
}
void RaceRules::update(std::span<CarSlot> cars,std::span<const signed char> order,int lap_length){
    if(cars.empty() || cars.size()>6 || order.size()!=cars.size() || lap_length<=0)throw std::invalid_argument("Invalid catch-up field");
    unsigned seen=0;for(auto id:order){if(id<0 || unsigned(id)>=cars.size() || (seen&(1u<<id)))throw std::invalid_argument("Invalid catch-up order");seen|=1u<<id;}
    if(!enabled_)return;
    const auto* p=parameters_.data()+16;
    // catchup_params_init(1), kept explicit instead of relying on adjacent BSS.
    g_gtmain_ai_base_handicap_q12=p[0]*g_gtmain_ai_handicap_global_scale/100;
    g_gtmain_ai_lead_slowdown_max_q12=p[3]*4096/100;
    g_gtmain_ai_lead_slowdown_start_gap=p[4]*65536;g_gtmain_ai_lead_slowdown_peak_gap=p[5]*10*65536;
    g_gtmain_ai_trail_boost_max_q12=p[6]*4096/100;
    g_gtmain_ai_trail_boost_start_gap=p[7]*65536;g_gtmain_ai_trail_boost_peak_gap=p[8]*10*65536;
    auto player=std::find(order.begin(),order.end(),0);unsigned rank=static_cast<unsigned>(player-order.begin());
    native_catchup_length_ptr=&lap_length;
    // step_race_physics walks inward neighbours on either side of the player.
    for(unsigned i=0;i<rank;++i)ai_update_catchup(&cars[order[i+1]].phys,&cars[order[i]].phys);
    for(unsigned i=rank+1;i<cars.size();++i)ai_update_catchup(&cars[order[i-1]].phys,&cars[order[i]].phys);
    native_catchup_length_ptr=nullptr;
}
}
