#include "championship.hpp"
extern "C" {
#include "../../src/GTMAIN/car_physics.h"
}
#include <algorithm>
#include <bit>
#include <iostream>
#include <stdexcept>
extern "C" {
alignas(CarSlot) char g_gtmain_car_slots[sizeof(CarSlot)*6]{};
int g_gtmain_race_rng_seed=0,g_gtmain_race_order_list_head=0,replay_mode=0;
short g_gtmain_total_entrant_slots=6;
unsigned char g_gtmain_grid_order_map[6]{};
void generate_qualifying_times(int);
void sort_race_standings();
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned comparisons=0,zeros=0;auto* cars=reinterpret_cast<CarSlot*>(g_gtmain_car_slots);
    for(unsigned series=0;series<22;++series)for(auto round:championship_definition(system,series).rounds)for(unsigned seed=0;seed<1000;++seed){
        auto target=round.qualifying_time_ms;auto player=target-1000+seed*3;auto actual=championship_qualifying(target,player,seed);
        if((seed*17u+17u)%500==0){check(actual.times[1]==target,"Zero-spread qualifying time");++zeros;continue;}
        for(unsigned i=0;i<6;++i){cars[i]={};cars[i].entry=i;cars[i].flags=i?0:1;cars[i].finish_time=i?0:player;}
        g_gtmain_race_rng_seed=std::bit_cast<int>(seed);generate_qualifying_times(target);sort_race_standings();
        for(unsigned i=0;i<6;++i)check(actual.times[i]==cars[i].finish_time && actual.order[g_gtmain_grid_order_map[i]]==i,"Original qualifying times/order mismatch");
        check(actual.player_rank==g_gtmain_grid_order_map[0],"Original qualifying rank mismatch");++comparisons;
    }
    for(unsigned seed:{0u,42u,0xffffffffu}){auto baseline=championship_qualifying(60000,60000,seed);auto tie=championship_qualifying(60000,baseline.times[1],seed);
        check(std::find(tie.order.begin(),tie.order.end(),0)<std::find(tie.order.begin(),tie.order.end(),1),"Equal-time slot order changed");}
    bool rejected=false;try{championship_qualifying(0,100,0);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid target accepted");
    std::cout<<"PASS: "<<comparisons<<" original qualifying time/rank comparisons, "<<zeros<<" zero-spread seeds and stable ties\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
