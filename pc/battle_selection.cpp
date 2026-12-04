#include "battle_selection.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
signed char native_battle_g_gtos_menu_cmd_maker_p1[2]{},native_battle_g_gtos_menu_cmd_model_p1[2]{};
signed char native_battle_g_gtos_menu_cmd_color_p1[2]{},native_battle_g_gtos_menu_cmd_setting_p1[2]{},native_battle_g_gtos_menu_cmd_gear_p1[2]{};
signed char native_battle_g_gtos_car_sel_color_idx[2]{},native_battle_g_gtos_car_sel_color_count[2]{};
signed char native_battle_g_gtos_car_sel_img_slot[2]{},native_battle_g_gtos_car_sel_step_p1[2]{};
short native_battle_g_gtos_car_sel_rot_angle[2]{};
extern unsigned char k_gtos_arcade_maker_car_counts[];
int native_battle_battle_2p_update_player(int,char*,char*,signed char*,char*,char*,char*,char*);
int machine_default_color(int,int,int);
void menu_list_reset(MenuList*);
}
namespace {thread_local turismo::BattleSelection* active=nullptr;}
extern "C" {
// CD scheduling is replaced by explicit synchronous native asset requests.
void native_battle_carcade_poll_player_load(int){}
void native_battle_carcade_upload_car_step(int,int,int){}
void native_battle_carcade_cancel_player_load(int){}
void native_battle_carcade_select_car_slot(int,int){}
void native_battle_machine_bind_banner_slot(char*,char* stats,int model,int){stats[model*4]=0;}
void native_battle_machine_load_image(int maker,int model,int slot){active->request_banner(maker,model,slot);}
int native_battle_arcade_car_color_count(int maker,int model){return active->colors(maker,model);}
void native_battle_battle_2p_init_player_cars(int player){active->initialize_car(player);}
}
namespace turismo {
BattleSelection::BattleSelection(MenuRenderer& drawing,unsigned makers,std::function<unsigned(unsigned,unsigned)> colors)
    :drawing_(drawing),color_count_(std::move(colors)){
    if(makers<6 || makers>10 || !color_count_)throw std::invalid_argument("Invalid two-player selection catalog");
    for(unsigned i=0;i<2;++i){auto& p=players_[i];p.selection.mode=2;p.image_slot=i*2;
        for(auto& item:p.maker_items)item={3,96,nullptr};
        p.makers={static_cast<signed char>(makers),0,3,127,p.maker_items.data(),0,18,1,0,0};
        p.cars={4,0,128,24,0,reinterpret_cast<char*>(p.car_items.data()),0,0,0,0};
    }
}
unsigned BattleSelection::colors(unsigned maker,unsigned model)const{
    if(maker>=unsigned(players_[0].makers.count) || model>=k_gtos_arcade_maker_car_counts[maker])throw std::out_of_range("Two-player car selection");
    auto count=color_count_(maker,model);if(!count || count>16)throw std::invalid_argument("Invalid two-player paint count");return count;
}
void BattleSelection::request_banner(unsigned maker,unsigned model,unsigned slot,bool initialize_stats){
    if(!result_ || slot>3)throw std::logic_error("Invalid two-player asset request");
    colors(maker,model);result_->banners.push_back({slot/2,maker,model,slot,initialize_stats});
}
void BattleSelection::initialize_car(unsigned index){
    auto& p=players_.at(index);auto maker=native_battle_g_gtos_menu_cmd_maker_p1[index];
    menu_list_reset(&p.cars);p.cars.timer=0;
    native_battle_g_gtos_car_sel_img_slot[index]=static_cast<signed char>(index*2);
    native_battle_g_gtos_car_sel_rot_angle[index]=0xe00;
    auto count=colors(maker,0);native_battle_g_gtos_car_sel_color_count[index]=static_cast<signed char>(count);
    native_battle_g_gtos_car_sel_color_idx[index]=static_cast<signed char>(machine_default_color(count,0,index));
    request_banner(maker,0,index*2,true);
}
void BattleSelection::resume(){for(auto& p:players_)p.step=3;}
BattleSelectionStep BattleSelection::update(const std::array<::PadState,2>& pads){
    if(active)throw std::logic_error("Nested two-player selection");
    BattleSelectionStep result;active=this;result_=&result;
    struct Cleanup {BattleSelection& owner;~Cleanup(){owner.result_=nullptr;active=nullptr;}} cleanup{*this};
    for(unsigned i=0;i<2;++i){const auto& p=players_[i];
        native_battle_g_gtos_menu_cmd_maker_p1[i]=static_cast<signed char>(p.selection.maker);
        native_battle_g_gtos_menu_cmd_model_p1[i]=static_cast<signed char>(p.selection.model);
        native_battle_g_gtos_menu_cmd_color_p1[i]=static_cast<signed char>(p.selection.color);
        native_battle_g_gtos_menu_cmd_setting_p1[i]=static_cast<signed char>(p.selection.handling);
        native_battle_g_gtos_menu_cmd_gear_p1[i]=static_cast<signed char>(p.selection.gear);
        native_battle_g_gtos_car_sel_color_idx[i]=static_cast<signed char>(p.color);
        native_battle_g_gtos_car_sel_color_count[i]=static_cast<signed char>(p.color_count);
        native_battle_g_gtos_car_sel_img_slot[i]=static_cast<signed char>(p.image_slot);
        native_battle_g_gtos_car_sel_step_p1[i]=static_cast<signed char>(p.step);
        native_battle_g_gtos_car_sel_rot_angle[i]=p.angle;
    }
    int results[2]{};
    drawing_.invoke([&]{for(unsigned i=0;i<2;++i){auto& p=players_[i];auto pad=pads[i];
        results[i]=native_battle_battle_2p_update_player(i,reinterpret_cast<char*>(&pad),reinterpret_cast<char*>(&p.makers),
            reinterpret_cast<signed char*>(&p.cars),reinterpret_cast<char*>(p.car_items.data()),p.stats.data(),
            reinterpret_cast<char*>(&p.handling),reinterpret_cast<char*>(&p.gear));
    }return 0;},[&](int sound){result.sounds.push_back(sound);});
    for(unsigned i=0;i<2;++i){auto& p=players_[i];
        p.selection.maker=native_battle_g_gtos_menu_cmd_maker_p1[i];p.selection.model=native_battle_g_gtos_menu_cmd_model_p1[i];
        p.selection.color=native_battle_g_gtos_menu_cmd_color_p1[i];p.selection.handling=native_battle_g_gtos_menu_cmd_setting_p1[i];p.selection.gear=native_battle_g_gtos_menu_cmd_gear_p1[i];
        p.color=native_battle_g_gtos_car_sel_color_idx[i];p.color_count=native_battle_g_gtos_car_sel_color_count[i];
        p.image_slot=native_battle_g_gtos_car_sel_img_slot[i];p.step=native_battle_g_gtos_car_sel_step_p1[i];p.angle=native_battle_g_gtos_car_sel_rot_angle[i];
    }
    if(results[0]<0 || results[1]<0){result.action=BattleSelectionAction::Back;result.sounds.push_back(2);}
    else if(results[0]>0 && results[1]>0){result.action=BattleSelectionAction::Ready;result.sounds.push_back(4);resume();}
    return result;
}
}
