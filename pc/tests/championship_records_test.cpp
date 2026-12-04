#include "championship_records.hpp"
#include "championship.hpp"
#include "save_game.hpp"
#include <iostream>
#include <set>
using namespace turismo;
extern "C" {
alignas(4) unsigned char g_gtmain_player_credits[30000]{};
int g_gtmain_active_series_or_license_class=0;
int current_gt_event_record();
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");SystemData system(argv[1]);Bytes state(46048,0xa5);
    std::fill_n(state.begin()+championship_records_offset,championship_records_size,0);ChampionshipRecords records(state);std::set<unsigned> indices;
    for(unsigned series=0;series<22;++series){auto definition=championship_definition(system,series);
        for(unsigned round=0;round<definition.rounds.size();++round){
            g_gtmain_active_series_or_license_class=series;g_gtmain_player_credits[27572]=series;g_gtmain_player_credits[27573]=round;
            auto native=reinterpret_cast<unsigned char*>(current_gt_event_record());
            unsigned index=championship_record_index(series,round);check(native-g_gtmain_player_credits==16512+index*84,"Original event record pointer mismatch");check(indices.insert(index).second,"Aliased championship record");
            auto before=state;unsigned at=championship_records_offset+index*84;
            check(records.store(series,round,false,17,60000,60000)==3,"New qualifying records missing");
            check(records.store(series,round,true,23,59000,180000)==3,"New final records missing");
            auto best=records.event(series,round);check(best[0].time==59000 && best[0].car_id==23 && best[1].time==60000 && best[1].car_id==17 && best[2].time==180000,"Qualifying/final records overlap");
            auto unchanged=state;check(records.store(series,round,true,30,59000,180000)==0 && state==unchanged,"Equal records replaced holder");
            check(records.store(series,round,true,30,60000,179000)==2,"Total-only improvement");
            check(records.store(series,round,false,31,58000,61000)==1,"Lap-only improvement");
            records.name(series,round,false,1,"LAP");records.name(series,round,true,2,"FINAL");
            check(std::string(reinterpret_cast<char*>(state.data()+at))=="LAP" && state[at+28]==0 && std::string(reinterpret_cast<char*>(state.data()+at+56))=="FINAL","Record naming changed wrong entry");
            for(unsigned i=0;i<state.size();++i)if(!(i>=at && i<at+84) && !(i>=free_run_name_offset && i<free_run_name_offset+12))check(state[i]==before[i],"Record write changed unrelated state");
            for(unsigned row=0;row<3;++row)for(unsigned i=18;i<28;++i)check(state[at+row*28+i]==0,"Reserved record bytes changed");
        }
    }
    check(indices.size()==64,"Missing original records");auto before=state;
    for(auto invalid:std::array<std::array<unsigned,5>,5>{{{22,0,1,1,1},{0,3,1,1,1},{0,0,344,1,1},{0,0,1,0,1},{0,0,1,2,1}}}){
        bool rejected=false;try{records.store(invalid[0],invalid[1],true,invalid[2],invalid[3],invalid[4]);}catch(const std::exception&){rejected=true;}check(rejected && state==before,"Invalid result mutated save");}
    std::filesystem::create_directories(argv[2]);auto path=std::filesystem::path(argv[2])/"records.sav";write_game_save(path,state);Bytes loaded(46048);check(load_game_save(path,loaded),"Reload records");
    check(std::equal(state.begin()+championship_records_offset,state.begin()+championship_records_offset+championship_records_size,loaded.begin()+championship_records_offset),"Record bytes failed save roundtrip");
    std::cout<<"PASS: all 64 original C event offsets, qualifying/final/lap isolation, strict improvements, names/reserved bytes, invalid-result atomicity and save/reload\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
