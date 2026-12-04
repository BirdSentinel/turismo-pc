#include "time_attack_progress.hpp"
#include <array>
#include <cstring>
#include <iostream>
extern "C" {
unsigned char g_gtmain_course_ranking_idx=0;
short g_gtmain_race_lap_limit=2;
char g_gtmain_race_entries[76]{};
int g_gtmain_best_lap_record_ms=0,g_gtmain_new_best_lap_flag=0,g_gtmain_new_total_record_flag=0;
char g_gtmain_arcade_time_attack_rankings[1440]{},g_gtmain_sim_time_attack_rankings[540]{},g_gtmain_replay_primary_buf[4]{};
int g_gtmain_lap_times_ms[100]{};
unsigned ghost_time=0;int shown_mask=0,shown_rank=-2,shown_hifi=-1;
void update_ghost_replay(unsigned value){ghost_time=value;}
int show_hifi_time_attack_result(int flags,int rank,void*,void*,void*,int,unsigned){shown_mask=flags;shown_rank=rank;shown_hifi=1;return 0;}
int show_time_attack_result(int flags,int rank,void*,void*,void*,int,unsigned){shown_mask=flags;shown_rank=rank;shown_hifi=0;return 0;}
int time_attack_result(int);
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
unsigned read(const auto& block,unsigned offset){unsigned n=0;for(unsigned i=0;i<4;++i)n|=unsigned(block[offset+i])<<(8*i);return n;}
void write(auto& block,unsigned offset,unsigned n){for(unsigned i=0;i<4;++i)block[offset+i]=static_cast<std::uint8_t>(n>>(8*i));}
int main(){try{
    unsigned comparisons=0;
    for(unsigned hifi=0;hifi<2;++hifi)for(unsigned course=0;course<(hifi?3u:8u);++course){
        std::array<std::uint8_t,2332> records{};
        // Distinct names and reserved bytes detect incomplete row moves.
        unsigned base=(hifi?1760:320)+course*180;
        for(unsigned row=0;row<9;++row){records[base+row*20]='A'+row;records[base+row*20+1]='B';
            for(unsigned i=10;i<20;++i)records[base+row*20+i]=row*11+i;}
        for(unsigned run=0;run<32;++run){
            unsigned total=run<10?100000+run*1000:run<20?110000-(run-10)*1500:100000;
            TimeAttackResult result{bool(hifi),course,(run*31)%344,45000+(run%5)*100,total};
            auto before=records;
            std::memcpy(g_gtmain_arcade_time_attack_rankings,records.data()+320,1440);
            std::memcpy(g_gtmain_sim_time_attack_rankings,records.data()+1760,540);
            g_gtmain_course_ranking_idx=static_cast<unsigned char>(course);
            std::uint16_t car=static_cast<std::uint16_t>(result.car_id);std::memcpy(g_gtmain_race_entries,&car,2);
            std::memcpy(g_gtmain_replay_primary_buf,&total,4);
            g_gtmain_best_lap_record_ms=result.best_lap_ms;
            g_gtmain_new_best_lap_flag=!read(records,base+4) || result.best_lap_ms<read(records,base+4);
            g_gtmain_new_total_record_flag=!read(records,base+24) || total<read(records,base+24);
            time_attack_result(hifi);
            auto changed=store_time_attack_result(records,result);
            check(changed.mask==shown_mask && changed.rank==shown_rank && shown_hifi==hifi,"Original rank/record flags mismatch");
            check(ghost_time==total,"Original US ghost time contract changed");
            std::memcpy(before.data()+320,g_gtmain_arcade_time_attack_rankings,1440);
            std::memcpy(before.data()+1760,g_gtmain_sim_time_attack_rankings,540);
            check(records==before,"Original ranking bytes mismatch");++comparisons;
            for(unsigned row=2;row<9;++row)if(read(records,base+row*20+4))
                check(read(records,base+(row-1)*20+4)<=read(records,base+row*20+4),"Ranking is not sorted");
        }
        auto before=records;bool rejected=false;
        try{store_time_attack_result(records,{bool(hifi),hifi?3u:8u,0,500,1000});}catch(const std::invalid_argument&){rejected=true;}
        check(rejected && before==records,"Out-of-range course modified records");
    }
    std::cout<<"PASS: "<<comparisons<<" original time_attack_result comparisons, all 11 courses, ties, full rankings, best laps and complete row preservation\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
