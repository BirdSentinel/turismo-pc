#include "championship.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
struct Entry {
    char before_next[8];Entry* next;char padding[24];
    unsigned short place,points;char tail[3340];
};
static_assert(sizeof(Entry)==3380 && offsetof(Entry,place)==36 && offsetof(Entry,points)==38);
extern "C" {
alignas(Entry) char g_gtmain_car_slots[sizeof(Entry)*6]{};
signed char g_gtmain_champ_place_points[20]={9,6,4,3,2,1};
int g_gtmain_champ_standings_head=0,g_gtmain_champ_overall_place=0;
short g_gtmain_active_car_count=6;
unsigned char g_gtmain_grid_order_map[6]{};
void sort_championship_standings();
void promote_player_rank_slot();
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
ChampionshipStandings compare(const std::array<std::uint16_t,6>& points,const std::array<unsigned,6>& order){
    auto actual=championship_standings(points,order);auto* cars=reinterpret_cast<Entry*>(g_gtmain_car_slots);
    for(unsigned i=0;i<6;++i){cars[i]={};cars[i].points=points[i];}
    for(unsigned i=0;i<6;++i)cars[order[i]].place=static_cast<unsigned short>(i);
    sort_championship_standings();auto* entry=reinterpret_cast<Entry*>(g_gtmain_champ_standings_head);
    for(unsigned i=0;i<6;++i){check(actual.points[i]==cars[i].points,"Original points mismatch");check(entry && actual.order[i]==unsigned(entry-cars),"Original standings order mismatch");entry=entry->next;}
    check(!entry && actual.player_rank==unsigned(g_gtmain_champ_overall_place&255),"Original overall rank mismatch");return actual;
}
int main(){try{
    std::array<unsigned,6> order{0,1,2,3,4,5};unsigned comparisons=0;
    do {
        for(auto points:std::array<std::array<std::uint16_t,6>,5>{{{0,0,0,0,0,0},{9,6,4,3,2,1},{1,2,3,4,6,9},{65535,65534,65533,65532,65531,65530},{12,12,12,12,12,12}}}){compare(points,order);++comparisons;}
        auto slots=championship_grid_slots(order);
        for(unsigned i=0;i<6;++i)g_gtmain_grid_order_map[order[i]]=static_cast<unsigned char>(i);
        promote_player_rank_slot();
        for(unsigned i=0;i<6;++i)check(slots[g_gtmain_grid_order_map[i]]==i,"Original grid promotion mismatch");
    }while(std::next_permutation(order.begin(),order.end()));
    auto tie=compare({0,3,5,6,7,8},order);
    check(tie.order==std::array<unsigned,6>{5,4,3,2,1,0} && tie.player_rank==5,"Equal-point tie rule changed");
    std::array<std::uint16_t,6> totals{};std::uint32_t seed=12345;
    for(unsigned round=0;round<1000;++round){
        for(unsigned i=5;i>0;--i){seed=seed*1664525u+1013904223u;std::swap(order[i],order[seed%(i+1)]);}
        totals=compare(totals,order).points;++comparisons;
        auto grid=championship_grid_slots(order);auto previous=totals;
        for(unsigned i=0;i<6;++i)totals[i]=previous[grid[i]];
        check(totals[0]==previous[0],"Grid reorder moved player points");
    }
    for(auto bad:std::array<std::array<unsigned,6>,3>{{{0,1,2,3,4,4},{0,1,2,3,4,6},{0,1,2,3,4,~0u}}}){
        bool rejected=false;try{championship_standings(totals,bad);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid finish order accepted");
        rejected=false;try{championship_grid_slots(bad);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid grid accepted");
    }
    std::cout<<"PASS: "<<comparisons<<" original championship standings comparisons, all 720 grid permutations, ties, overflow and invalid orders\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
