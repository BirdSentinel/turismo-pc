#include "free_run_records.hpp"
#include "save_game.hpp"
#include <cstring>
#include <iostream>
extern "C" {
alignas(4) unsigned char reference_free_run_records[1176+336]{};
unsigned char g_gtmain_course_ranking_idx=0;
short g_gtmain_race_lap_limit=2;
char g_gtmain_race_entries[76]{},g_gtmain_replay_primary_buf[4]{};
int g_gtmain_best_lap_record_ms=0,g_gtmain_best_total_record_ms=0,g_gtmain_new_best_lap_flag=0,g_gtmain_new_total_record_flag=0;
int g_gtmain_lap_times_ms[100]{};
unsigned ghost_time=0;int shown_mask=0;
void update_ghost_replay(unsigned value){ghost_time=value;}
int show_time_trial_result(int mask,int lap,int total,int,int count,int time){
    shown_mask=mask;
    if(lap!=reinterpret_cast<int>(reference_free_run_records+g_gtmain_course_ranking_idx*56) || total!=lap+28 || count!=2 || unsigned(time)!=ghost_time)throw std::runtime_error("Original record pointer/result contract");
    return 0;
}
int show_hifi_time_trial_result(int,int,int,int,int,int){throw std::runtime_error("Unexpected Simulation Hi-Fi result");}
void store_free_run_record(int);
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    std::array<std::uint8_t,46048> state{};for(unsigned i=0;i<state.size();++i)state[i]=std::uint8_t(i*17+31);
    for(unsigned row=0;row<42;++row)std::fill_n(state.begin()+free_run_records_offset+row*28+12,4,0);
    FreeRunRecords records(state);unsigned comparisons=0,seen_masks=0;
    for(unsigned course=0;course<21;++course)for(unsigned run=0;run<40;++run){
        TimeAttackResult result{false,course,(run*31+course)%344,(run<20?45000u:44000u)+(run%5)*100,run<10?100000+run*1000:run<20?110000-(run-10)*1500:100000};
        auto best=records.course(course);auto expected=state;
        std::copy_n(state.begin()+free_run_records_offset,free_run_records_size,reference_free_run_records);
        g_gtmain_course_ranking_idx=static_cast<unsigned char>(course);
        g_gtmain_new_best_lap_flag=!best[0].time || result.best_lap_ms<best[0].time;
        g_gtmain_new_total_record_flag=!best[1].time || result.total_ms<best[1].time;
        g_gtmain_best_lap_record_ms=g_gtmain_new_best_lap_flag?result.best_lap_ms:best[0].time;
        g_gtmain_best_total_record_ms=g_gtmain_new_total_record_flag?result.total_ms:best[1].time;
        auto car=std::uint16_t(result.car_id);std::memcpy(g_gtmain_race_entries,&car,2);std::memcpy(g_gtmain_replay_primary_buf,&result.total_ms,4);
        store_free_run_record(0);auto mask=records.store(result);
        std::copy_n(reference_free_run_records,free_run_records_size,expected.begin()+free_run_records_offset);
        check(state==expected && mask==unsigned(shown_mask) && ghost_time==result.total_ms,"Original free-run record mismatch");seen_masks|=1u<<mask;++comparisons;
    }
    check(seen_masks==15,"Missing independent lap/total/tied record cases");auto before=state;
    for(auto invalid:{TimeAttackResult{false,21,0,500,1000},TimeAttackResult{true,0,0,500,1000},TimeAttackResult{false,0,344,500,1000},TimeAttackResult{false,0,0,0,1000},TimeAttackResult{false,0,0,1001,1000},TimeAttackResult{false,0,0,500,0x80000000u}}){
        bool rejected=false;try{records.store(invalid);}catch(const std::invalid_argument&){rejected=true;}check(rejected && state==before,"Invalid result mutated save");
    }
    auto save=pack_game_save(state);std::array<std::uint8_t,46048> restored{};unpack_game_save(restored,save);
    check(std::equal(state.begin()+free_run_records_offset,state.begin()+free_run_records_offset+free_run_records_size,restored.begin()+free_run_records_offset),"Simulation records lost in save roundtrip");
    bool rejected=false;try{FreeRunRecords truncated(std::span<std::uint8_t>(state).first(free_run_records_offset+free_run_records_size-1));}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Truncated record state accepted");
    for(unsigned course=0;course<21;++course)for(unsigned mask=0;mask<4;++mask){
        auto expected=state;std::string name="ABCDEFGHIJK";
        auto write=[&](unsigned at){std::copy(name.begin(),name.end(),expected.begin()+at);expected[at+11]=0;};
        if(mask&1)write(free_run_records_offset+course*56);if(mask&2)write(free_run_records_offset+course*56+28);if(mask)write(free_run_name_offset);
        records.name(course,mask,name);check(state==expected,"Simulation name touched wrong records");
        if(mask)check(records.last_name()==name,"Remembered Simulation name lost");
    }
    before=state;rejected=false;try{records.name(0,3,"TWELVECHARS!");}catch(const std::invalid_argument&){rejected=true;}check(rejected && state==before,"Overlong Simulation name mutated state");
    std::cout<<"PASS: "<<comparisons<<" original free-run record comparisons, all 21 courses, ties, independent bests, names/reserved bytes, save boundaries and roundtrip\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
