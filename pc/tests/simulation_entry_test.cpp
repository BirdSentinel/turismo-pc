#include "simulation_entry.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
namespace {const CarDatabase* database;const CarSettings* selected;SimulationEntryProgress progress;int notice,sounds;}
extern "C" {
unsigned short g_gtmenu_cur_page_id=123;
int garage_get_current_car(){return selected?0:-1;}
int garage_get_car(int){return 1;}
int license_get_award(int tier){return progress.license_awards.at(tier-1);}
int get_race_trophy_us(int i){return progress.league_trophies.at(i);}
int car_has_fitted_parts(int){return has_fitted_race_parts(*selected);}
int car_matches_race_filter(int,int field,int value){return matches_race_filter(*database,*selected,static_cast<RaceCarFilter>(field),value);}
void menu_play_sfx_gtmenu(int sound){if(sound!=6)throw std::runtime_error("Unexpected entry sound");++sounds;}
void confirm_open(int id,int unused,unsigned short page,int kind){if(unused || page!=123 || kind!=2)throw std::runtime_error("Original notice context");notice=id;}
int check_league_entry(int);
int check_special_event_entry(int);
int check_nationality_event_entry(int);
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");CarDatabase db{std::filesystem::path(argv[1])};database=&db;unsigned comparisons=0;
    auto compare=[&](const CarSettings* car,unsigned mask,unsigned trophies){selected=car;
        for(unsigned i=0;i<3;++i){progress.license_awards[i]=(mask&(1u<<i))?3:0;progress.league_trophies[i]=(trophies&(1u<<i))?1:0;}
        for(unsigned group=0;group<3;++group)for(unsigned event=0;event<(group==0?4u:group==1?6u:12u);++event){
            notice=0;sounds=0;auto result=group==0?check_league_entry(event):group==1?check_special_event_entry(event):check_nationality_event_entry(event);
            auto actual=simulation_entry_notice(db,car,static_cast<SimulationEventGroup>(group),event,progress);
            check(actual==(car?notice:-1) && (actual==0)==bool(result),"Original event admission/notice mismatch");
            check(sounds==(actual>0?1:0),"Original rejection sound mismatch");++comparisons;
        }
    };
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){CarSettings car;auto row=db.row(group,id);std::copy_n(row.begin(),96,car.begin());if(!(car[0]|(car[1]&15)))continue;
        for(unsigned mask=0;mask<8;++mask)for(unsigned trophies=0;trophies<8;++trophies)compare(&car,mask,trophies);
        for(unsigned event=0;event<5;++event)check(simulation_entry_notice(db,&car,SimulationEventGroup::Spot,event,{})==0,"Spot event unexpectedly gated");
    }
    compare(nullptr,0,0);compare(nullptr,7,7);
    auto car=db.settings("tstln",0);progress.license_awards={1,1,1};progress.league_trophies={1,1,2};
    check(simulation_entry_notice(db,&car,SimulationEventGroup::League,3,progress)==16,"Non-winning trophy accepted");
    for(unsigned group=0;group<4;++group){bool rejected=false;try{simulation_entry_notice(db,&car,static_cast<SimulationEventGroup>(group),100,progress);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid event accepted");}
    Bytes state(46048,0xa5);for(unsigned i=0;i<3;++i){state[11163+8*i]=i;state[16556+i]=3-i;}
    auto before=state;auto saved=simulation_entry_progress(state);
    check(saved.license_awards==std::array<std::uint8_t,3>{0,1,2} && saved.league_trophies==std::array<std::uint8_t,3>{3,2,1} && state==before,"Shared save progress offsets/preservation");
    bool rejected=false;try{simulation_entry_progress(std::span(state).first(16558));}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Truncated progress accepted");
    std::cout<<"PASS: "<<comparisons<<" original C admission/notice comparisons, all 803 cars, license/trophy combinations, missing car and spot entry\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
