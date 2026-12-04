#include "arcade_progress.hpp"
#include <array>
#include <iostream>
#include <algorithm>
#include <cstring>
extern "C" {
#include "../src/GTMAIN/race_entry.h"
int g_gtmain_arcade_class_idx=0,g_gtmain_race_lap_limit=2,next_exe=0;
unsigned char g_gtmain_course_ranking_idx=0;
char g_gtmain_player_finish_rank=0;
int g_gtmain_best_lap_record_ms=0,g_gtmain_best_total_record_ms=0;
int g_gtmain_new_best_lap_flag=0,g_gtmain_new_total_record_flag=0;
char g_gtmain_arcade_progress_records[2800]{};
RaceEntry g_gtmain_race_entries[6]{};
int g_gtmain_lap_times_ms[100]{};
int arcade_entry_unlocked(int){return 0;}
int all_arcade_tracks_cleared_normal();
int all_arcade_tracks_cleared_hard(){return 0;}
void show_arcade_race_result(){}
int arcade_race_result();
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
unsigned read(std::span<const std::uint8_t> data,unsigned at){
    unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(data[at+i])<<(8*i);return value;
}
int main(){try{
    for(unsigned course=0;course<8;++course)for(unsigned difficulty=0;difficulty<3;++difficulty)
    for(unsigned category=0;category<3;++category){
        std::array<std::uint8_t,2332> records{};
        records[course*40]=0x41;records[course*40+19]=0x72;
        ArcadeRaceResult result{course,difficulty,category,343,1,59999,120001};
        check(store_arcade_result(records,result)==3,"First records missing");
        check(read(records,course*40+4)==59999 && read(records,course*40+24)==120001,"Incorrect record offsets/times");
        check(records[course*40+8]==87 && records[course*40+9]==1,"Car ID truncated");
        check(records[course*40]==0x41 && records[course*40+19]==0x72,"Name/reserved bytes overwritten");
        check(records[2300+course*4+category]==0,"Loss unlocked a course");
        auto saved=records;
        check(store_arcade_result(records,result)==0 && saved==records,"Tie replaced existing record");
        ++result.best_lap_ms;++result.total_ms;result.car_id=10;
        check(store_arcade_result(records,result)==0 && saved==records,"Slower run replaced record");
        result.rank=0;store_arcade_result(records,result);
        saved[2300+course*4+category]=1u<<difficulty;
        check(saved==records,"Win modified unrelated records/flags");
        result.best_lap_ms=59000;
        check(store_arcade_result(records,result)==1 && read(records,course*40+24)==120001,"Lap-only improvement changed total");
        result.total_ms=119000;
        check(store_arcade_result(records,result)==2,"Total-only improvement");
        for(unsigned d=0;d<3;++d){result.difficulty=d;store_arcade_result(records,result);}
        check(records[2300+course*4+category]==7,"Difficulty bits did not accumulate");
        saved=records;result.course=8;
        bool rejected=false;try{store_arcade_result(records,result);}catch(const std::invalid_argument&){rejected=true;}
        check(rejected && records==saved,"Malformed result mutated progress");
        // Independently compiled original result writer is the layout oracle.
        result={course,difficulty,category,343,0,58000,118000};
        for(unsigned mask=0;mask<4;++mask)for(unsigned rank=0;rank<6;++rank){
            records=saved;result.rank=rank;
            result.best_lap_ms=(mask&1)?58000:60000;result.total_ms=(mask&2)?118000:121000;
            std::memcpy(g_gtmain_arcade_progress_records,records.data(),records.size());
            g_gtmain_arcade_progress_records[2493]=static_cast<char>(difficulty);
            g_gtmain_course_ranking_idx=static_cast<unsigned char>(course);
            g_gtmain_arcade_class_idx=category;g_gtmain_player_finish_rank=static_cast<char>(rank);
            g_gtmain_best_lap_record_ms=result.best_lap_ms;g_gtmain_best_total_record_ms=result.total_ms;
            g_gtmain_new_best_lap_flag=mask&1;g_gtmain_new_total_record_flag=(mask>>1)&1;
            g_gtmain_race_entries[0].id=343;arcade_race_result();
            check(store_arcade_result(records,result)==mask,"Record mask mismatch");
            check(std::memcmp(records.data(),g_gtmain_arcade_progress_records,records.size())==0,"Original Arcade result byte mismatch");
        }
    }
    for(unsigned course=0;course<8;++course)for(unsigned category=0;category<3;++category)
    for(unsigned difficulty=0;difficulty<3;++difficulty)for(unsigned rank=0;rank<6;++rank)for(unsigned prior:{0u,1u,2u,4u}){
        std::array<std::uint8_t,2332> records{};
        for(unsigned c=0;c<8;++c)for(unsigned k=0;k<3;++k)records[2300+c*4+k]=2;
        records[2300+course*4+category]=prior;
        ArcadeRaceResult result{course,difficulty,category,343,rank,58000,118000};
        std::memcpy(g_gtmain_arcade_progress_records,records.data(),records.size());
        g_gtmain_arcade_progress_records[2493]=static_cast<char>(difficulty);
        g_gtmain_course_ranking_idx=static_cast<unsigned char>(course);g_gtmain_arcade_class_idx=category;g_gtmain_player_finish_rank=static_cast<char>(rank);
        g_gtmain_best_lap_record_ms=result.best_lap_ms;g_gtmain_best_total_record_ms=result.total_ms;
        g_gtmain_new_best_lap_flag=g_gtmain_new_total_record_flag=1;next_exe=0;
        int original_ending=arcade_race_result();bool ending=false;
        check(store_arcade_result(records,result,&ending)==3,"Ending fixture record mask");
        check(ending==bool(original_ending) && ending==(next_exe!=0),"Automatic ending differs from original result routine");
        check(arcade_ending_unlocked(records)==bool(all_arcade_tracks_cleared_normal()),"Ending unlock differs from original routine");
        check(std::memcmp(records.data(),g_gtmain_arcade_progress_records,records.size())==0,"Ending award changed original progress bytes");
        store_arcade_result(records,result,&ending);check(!ending,"Repeated victory restarted ending");
    }
    std::cout<<"PASS: all Arcade course/difficulty/class results, strict records, win flags and 1728 original-C automatic ending transitions\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
