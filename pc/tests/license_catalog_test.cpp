#include "license_catalog.hpp"
#include <iostream>
#include <stdexcept>
#include <cstring>
extern "C" {
#include "../src/GTMAIN/license_test_info.h"
#include "../src/GTMAIN/race_ctrl.h"
unsigned char g_gtmain_active_event_kind=4;
signed char g_gtmain_license_test_outcome=0,g_gtmain_license_test_trophy=0;
alignas(4) unsigned char g_gtmain_car_slots[3380*6]{};
short g_gtmain_finish_phase=0,g_gtmain_finish_phase_timer=0;
unsigned short frame_rate=30;
RaceCtrl g_gtmain_race_ctrl_state{};
LicenseTestInfo reference_test{};
alignas(4) unsigned char reference_records[224]{};
LicenseTestInfo* current_license_test(){return &reference_test;}
void* current_license_time_targets(){return reference_records;}
int race_ctrl_check_car(void*){return 1;}
void set_total_time(int){}
void add_lap_time(int){}
void evaluate_license_test_result();
}
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};unsigned modes[5]{};
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test){auto d=license_definition(system,db,group,test);++modes[d.mode];
        check(d.index==group*8+test && d.car_id<344 && d.course_id<system.course_codes.size(),"License identifiers");
        auto spec=db.specification(d.car);check(spec.size()==386 && !d.car[92] && !d.car[93] && !d.car[94] && !(d.car[1]&240),"Original license car options");
        auto base=db.row(13,d.car[0]|((unsigned(d.car[1])&15)<<8));
        check(std::string(reinterpret_cast<const char*>(base.data()))==system.car_codes[d.car_id],"License settings silently fell back to another car");
        check(d.laps==(d.mode==4?5u:1u),"License mode lap count");
        auto t=d.default_targets;check(t.gold_ms<=t.silver_ms && t.silver_ms<=t.pass_ms,"Default license thresholds");
        check(t.medal(t.gold_ms)==3 && t.medal(t.gold_ms+1)==2 && t.medal(t.silver_ms)==2 && t.medal(t.silver_ms+1)==1 && t.medal(t.pass_ms)==1 && t.medal(t.pass_ms+1)==0,"Inclusive medal boundaries");
        Bytes records(224);auto empty=license_targets(d,records);check(empty.gold_ms==t.pass_ms && empty.silver_ms==t.pass_ms,"Original zero-record fallback");
        auto write=[&](unsigned at,unsigned value){for(unsigned i=0;i<4;++i)records[at+i]=std::uint8_t(value>>(i*8));};
        write(40,t.silver_ms);check(license_targets(d,records).gold_ms==t.silver_ms,"Missing gold fallback");
        write(12,t.gold_ms-100);auto live=license_targets(d,records);check(live.gold_ms==t.gold_ms-100 && live.silver_ms==t.silver_ms && live.pass_ms==t.pass_ms,"Current leaderboard targets ignored");
        for(unsigned gold:{0u,t.gold_ms,t.gold_ms-100})for(unsigned silver:{0u,t.silver_ms}){
            write(12,gold);write(40,silver);std::memcpy(reference_records,records.data(),224);reference_test.time_limit=t.pass_ms;
            auto targets=license_targets(d,records);
            for(unsigned time:{targets.gold_ms,targets.gold_ms+1,targets.silver_ms,targets.silver_ms+1,t.pass_ms,t.pass_ms+1}){
                g_gtmain_license_test_outcome=0;g_gtmain_license_test_trophy=-1;std::memset(g_gtmain_car_slots,0,sizeof(g_gtmain_car_slots));g_gtmain_race_ctrl_state.time=time;
                evaluate_license_test_result();check(unsigned(g_gtmain_license_test_trophy)==targets.medal(time),"Original license medal evaluation differs");
                check(g_gtmain_license_test_outcome==(time>t.pass_ms?-1:1),"Original license pass limit differs");
            }
        }
        std::cout<<group<<":"<<test<<" "<<system.car_codes[d.car_id]<<" "<<system.course_codes[d.course_id]<<" mode "<<d.mode<<" times "<<t.gold_ms<<"/"<<t.silver_ms<<"/"<<t.pass_ms<<'\n';
    }
    check(modes[1]==2 && modes[2]==12 && modes[3]==9 && modes[4]==1,"Unexpected US license mode counts");
    for(auto invalid:{std::pair{3u,0u},std::pair{0u,8u}}){bool rejected=false;try{license_definition(system,db,invalid.first,invalid.second);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid license accepted");}
    std::cout<<"PASS: all 24 original US license definitions, cars, courses and medal boundaries\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
