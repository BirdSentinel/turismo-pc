#include "speed_test_records.hpp"
#include "save_game.hpp"
#include "free_run_records.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
unsigned read(std::span<const std::uint8_t> b,unsigned at,unsigned count=4){unsigned v=0;for(unsigned i=0;i<count;++i)v|=unsigned(b[at+i])<<(i*8);return v;}
int main(){try{
    unsigned cases=0;
    for(unsigned kind=0;kind<3;++kind)for(unsigned occupied=0;occupied<=20;++occupied)for(unsigned position=0;position<=20;++position){
        Bytes state(46048,0xa5);std::fill_n(state.begin()+speed_test_records_offset,speed_test_records_size,0);SpeedTestRecords records(state);
        for(unsigned slot=0;slot<occupied;++slot){auto value=kind==2?30000-slot*1000:10000+slot*1000;
            check(records.store(kind,value,slot)==int(slot),"Original ranking insertion order");records.name(kind,slot,"DRIVER"+std::to_string(slot));}
        auto before=state;auto value=kind==2?30500-position*1000:9500+position*1000;auto expected=std::min(position,occupied);
        auto rank=records.store(kind,value,343);check(rank==(expected<20?int(expected):-1),"Wrong speed-test rank");
        auto table=records.table(kind);auto old=std::span<const std::uint8_t>(before).subspan(speed_test_records_offset+kind*560,560);
        for(unsigned slot=0;slot<20;++slot){auto row=table.subspan(slot*28,28);
            if(slot==expected){check(read(row,12)==value && read(row,16,2)==343,"Result value/car lost");for(unsigned j=0;j<28;++j)if(j<12 || j>=18)check(row[j]==0,"New record retained stale name/reserved bytes");}
            else {auto source=old.subspan((slot>expected?slot-1:slot)*28,28);check(std::equal(row.begin(),row.end(),source.begin()),"Ranking shift corrupted holder");}}
        for(unsigned i=0;i<state.size();++i)if(i<speed_test_records_offset+kind*560 || i>=speed_test_records_offset+(kind+1)*560)check(state[i]==before[i],"Result changed unrelated save data");
        if(rank>=0){records.name(kind,rank,"SDLDRIVER");check(records.last_name()=="SDLDRIVER","Remembered speed-test name");}
        Bytes restored(46048);unpack_game_save(restored,pack_game_save(state));auto loaded=SpeedTestRecords(restored).table(kind);check(std::equal(table.begin(),table.end(),loaded.begin()),"Speed rankings not preserved by game save");++cases;
    }
    for(unsigned kind=0;kind<3;++kind){Bytes state(46048);SpeedTestRecords records(state);
        for(unsigned i=0;i<20;++i)check(records.store(kind,10000,i)==int(i),"Equal result displaced previous holder");auto before=state;
        check(records.store(kind,10000,343)==-1 && state==before,"Full tied table changed");
        for(auto invalid:std::array<std::array<unsigned,3>,4>{{{3,1,1},{kind,0,1},{kind,1,344},{kind,kind==2?32768u:0x80000000u,1}}}){bool rejected=false;try{records.store(invalid[0],invalid[1],invalid[2]);}catch(const std::exception&){rejected=true;}check(rejected && state==before,"Invalid result mutated rankings");}
        bool rejected=false;try{records.name(kind,20,"BAD");}catch(const std::exception&){rejected=true;}check(rejected && state==before,"Invalid name slot mutated save");
    }
    std::cout<<"PASS: "<<cases<<" original C ranking placements across all three speed tests, empty/full/tied tables, record shifts, names, exact save isolation and persistence\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
