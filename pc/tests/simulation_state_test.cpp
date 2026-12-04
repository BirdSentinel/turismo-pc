#include "simulation_state.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" {
char g_gtmenu_gtos_player_state[46048];
void save_state_reset();
void set_player_credits_us(int value){std::memcpy(g_gtmenu_gtos_player_state+68,&value,4);}
void game_day_set(int value){std::memcpy(g_gtmenu_gtos_player_state+72,&value,4);}
void garage_set_current_car(int value){auto v=static_cast<short>(value);std::memcpy(g_gtmenu_gtos_player_state+88,&v,2);}
void* crt_memset(void* p,int value,int size){return std::memset(p,value,size);}
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    Bytes state(46048,0xa5);std::fill_n(state.begin()+72,4,0);std::memcpy(g_gtmenu_gtos_player_state,state.data(),state.size());
    save_state_reset();SimulationState game(state);game.enter();
    check(std::memcmp(state.data(),g_gtmenu_gtos_player_state,state.size())==0,"Native first entry differs from original US reset");
    check(game.credits()==10000 && game.day()==1 && game.current_car()==-1 && game.car_count()==0,"New game values");
    auto initial=state;game.enter();check(state==initial,"Repeated entry reset existing progress");
    state[90]=2;state[88]=0;state[89]=0;state[492]=7;state[493]=0x30;state[588]=8;state[589]=0x70;
    game.select_car(1);game.advance_day(3);check(game.day()==4 && game.current_car()==1,"Garage/day updates");
    auto before=state;for(unsigned i=0;i<5;++i)game.enter();check(state==before,"Menu entry corrupts packed car identifiers");
    auto save=pack_game_save(state);Bytes loaded(46048);unpack_game_save(loaded,save);SimulationState restored(loaded);restored.enter();
    check(restored.car(0)==game.car(0) && restored.car(1)==game.car(1) && restored.day()==4 && restored.current_car()==1,"Garage save roundtrip");
    bool rejected=false;try{game.select_car(2);}catch(const std::out_of_range&){rejected=true;}check(rejected && state==before,"Invalid selection modified save");
    rejected=false;try{game.advance_day(0x7fffffffu);}catch(const std::overflow_error&){rejected=true;}check(rejected && state==before,"Day overflow modified save");
    state[68]=state[69]=state[70]=255;state[71]=127;game.enter();check(game.credits()==2000000000u,"Original credit ceiling");
    state[90]=101;rejected=false;try{SimulationState invalid(state);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid garage count accepted");
    std::cout<<"PASS: original US initial state byte-for-byte, preservation of unrelated save data, garage selection/day persistence, stable packed IDs and validation\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
