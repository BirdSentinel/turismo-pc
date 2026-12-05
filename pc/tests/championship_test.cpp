#include <algorithm>
#include "championship.hpp"
#include <iostream>
#include <stdexcept>
#include <cstring>
namespace {const turismo::SystemData* source_system;unsigned resets;}
extern "C" {
alignas(void*) char g_gtmain_champ_event_table[22*24]{};
int g_gtmain_is_single_race_flag=0,g_gtmain_active_stage_phase=0;
signed char g_gtmain_pit_menu_stage_flag=0;
short g_gtmain_race_lap_limit=0;
unsigned char g_gtmain_configured_car_count=0,current_course=0,g_gtmain_active_series_or_license_class=0,g_gtmain_active_round_or_license_test=0;
void reset_loaded_cars(){++resets;}
int find_course_by_name(char* name){return source_system->course_index(name);}
int find_arcade_course_index(int){return 0;}
int setup_championship_stage(int);
int championship_result_theme();
char g_gtmain_session_settings[6]{};
unsigned char g_gtmain_course_ranking_idx=0;
int current_race_param_index();
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);CarDatabase database{std::filesystem::path(argv[1])};source_system=&system;unsigned rounds=0,lineups=0;
    constexpr unsigned counts[]={3,3,4,6,5,5,3,3,3,3,1,1,1,1,1,3,5,5,5,1,1,1};
    for(unsigned event=0;event<22;++event){auto definition=championship_definition(system,event);check(definition.rounds.size()==counts[event],"Original round count");
        std::vector<const char*> courses;for(auto round:definition.rounds)courses.push_back(system.course_codes[round.course_id].c_str());courses.push_back(nullptr);
        auto pointer=courses.data();auto laps=static_cast<unsigned short>(definition.laps);
        std::memcpy(g_gtmain_champ_event_table+event*24,&pointer,sizeof(pointer));std::memcpy(g_gtmain_champ_event_table+event*24+20,&laps,2);
        g_gtmain_active_series_or_license_class=event;
        check(championship_opponent_group(event)==unsigned(championship_result_theme()),"Original opponent settings group mismatch");
        for(unsigned player:{0u,42u,100u,200u,343u})for(unsigned seed:{0u,1u,0xdeadbeefu,0xffffffffu}){
            auto field=select_championship_opponents(system,event,player,0,seed);
            check(field==select_championship_opponents(system,event,player,0,seed),"Championship seed nondeterminism");
            auto settings=championship_opponent_settings(system,database,event,field);std::size_t previous=0;
            for(unsigned i=0;i<5;++i){auto car=field[i];auto found=std::find(definition.opponents.begin(),definition.opponents.end(),system.car_codes.at(car.car_id));
                check(found!=definition.opponents.end() && std::size_t(found-definition.opponents.begin())>=previous,"Opponent pool/order mismatch");previous=found-definition.opponents.begin();
                check(car.grid_slot==i && car.color<system.car_colors.at(car.car_id)[0],"Opponent grid/paint mismatch");
                check(settings[i]==database.settings(system.car_codes.at(car.car_id),championship_result_theme()),"Wrong opponent tuning template");
                database.specification(settings[i]);}
            ++lineups;
        }
        for(auto& car:definition.opponents)check(std::find(system.car_codes.begin(),system.car_codes.end(),car)!=system.car_codes.end(),"Unknown opponent code");
        for(unsigned round=0;round<definition.rounds.size();++round){check(definition.rounds[round].qualifying_time_ms>0,"Missing qualifying time");
            g_gtmain_session_settings[0]=2;g_gtmain_session_settings[1]=3;g_gtmain_session_settings[4]=event;g_gtmain_session_settings[5]=round;
            check(championship_parameter_index(event,round)==unsigned(current_race_param_index()),"Original race parameter row mismatch");
            auto pit=championship_stage(definition,round,ChampionshipPhase::Pit),qualify=championship_stage(definition,round,ChampionshipPhase::Qualifying),final=championship_stage(definition,round,ChampionshipPhase::Final);
            check(pit.pit && pit.cars==1 && pit.laps==0 && !qualify.pit && qualify.cars==1 && qualify.laps==1 && !final.pit && final.cars==6 && final.laps==definition.laps,"Championship phase rules");
            check(pit.course_id==qualify.course_id && pit.course_id==final.course_id && final.single_race==(counts[event]==1),"Phase course/single flag");++rounds;}
        for(unsigned round=0;round<definition.rounds.size();++round)for(auto phase:{ChampionshipPhase::Pit,ChampionshipPhase::Qualifying,ChampionshipPhase::Final}){
            g_gtmain_active_round_or_license_test=round;resets=0;auto stage=championship_stage(definition,round,phase);
            check(setup_championship_stage(phase==ChampionshipPhase::Pit?2:phase==ChampionshipPhase::Qualifying?0:1)==0,"Original stage rejected round");
            check(current_course==stage.course_id && g_gtmain_race_lap_limit==stage.laps && g_gtmain_configured_car_count==stage.cars && bool(g_gtmain_pit_menu_stage_flag)==stage.pit && bool(g_gtmain_is_single_race_flag)==stage.single_race,"Original C championship stage mismatch");
            check(resets==(phase==ChampionshipPhase::Final?1u:0u),"Original final reset behavior");}
        g_gtmain_active_round_or_license_test=definition.rounds.size();check(setup_championship_stage(2)==1,"Original series termination mismatch");
    }
    auto sunday=championship_definition(system,0);check(system.course_codes[sunday.rounds[0].course_id]=="mini" && sunday.rounds[0].qualifying_time_ms==45760 && sunday.purse[1]==3000 && sunday.laps==2,"US Sunday Cup fixture");
    auto endurance=championship_definition(system,21);check(system.course_codes[endurance.rounds[0].course_id]=="rev_outbahn" && endurance.laps==30 && endurance.purse[1]==150000,"Final interleaved endurance fixture");
    bool rejected=false;try{championship_definition(system,22);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid series accepted");
    rejected=false;try{championship_stage(sunday,3,ChampionshipPhase::Final);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Past-final round accepted");
    std::cout<<"PASS: 22 original US series, "<<rounds<<" rounds, "<<lineups<<" deterministic original five-draw lineups, group-specific specs, purses, qualification targets and stage rules\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
