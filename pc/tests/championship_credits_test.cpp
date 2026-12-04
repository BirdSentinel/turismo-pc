#include "championship.hpp"
#include "simulation_state.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" {
struct ChampEventPurseEntry {int* purse;int event_tables[5];};
ChampEventPurseEntry g_gtmain_champ_event_purses[22]{};
char g_gtmain_player_finish_rank=0;
int g_gtmain_player_credits=0,g_gtmain_active_series_or_license_class=0;
int menu_calls=0;std::array<int,5> menu{};
void prize_result_menu(int final,int rank,int amount,int total,int flags){++menu_calls;menu={final,rank,amount,total,flags};}
void award_race_credits(int);
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned comparisons=0;
    for(unsigned series=0;series<22;++series){auto event=championship_definition(system,series);std::array<int,9> purse;
        std::copy(event.purse.begin(),event.purse.end(),purse.begin());g_gtmain_champ_event_purses[series].purse=purse.data();
        for(unsigned final=0;final<2;++final)for(unsigned rank=0;rank<6;++rank)for(unsigned credits:{0u,10000u,1999999999u,2000000000u}){
            Bytes bytes(46048,0xa5);std::fill_n(bytes.begin()+72,4,0);SimulationState state(bytes);state.enter();
            std::memcpy(bytes.data()+68,&credits,4);auto expected=bytes;
            g_gtmain_active_series_or_license_class=series;g_gtmain_player_finish_rank=static_cast<char>(rank);g_gtmain_player_credits=credits;menu_calls=0;
            ::award_race_credits(final);auto award=state.award_race_credits(event.purse,final!=0,rank);
            std::memcpy(expected.data()+68,&g_gtmain_player_credits,4);
            check(bytes==expected,"Award changed unrelated save data or wrong credit balance");
            check(menu_calls==1 && menu==std::array<int,5>{int(final),int(rank),int(award.amount),int(award.total),0},"Original reward presentation mismatch");
            check(award.credited==award.total-credits && state.credits()==award.total,"Actual credited amount mismatch");
            if(!final && rank)check(!award.amount && bytes==expected,"Non-pole qualifier was paid");
            auto saved=pack_game_save(bytes);Bytes loaded(46048);unpack_game_save(loaded,saved);check(SimulationState(loaded).credits()==award.total,"Race award save roundtrip");++comparisons;
        }
    }
    Bytes bytes(46048);SimulationState state(bytes);std::array<unsigned,9> purse{};bool rejected=false;
    try{state.award_race_credits(purse,true,0);}catch(const std::logic_error&){rejected=true;}check(rejected,"Uninitialized race award accepted");state.enter();auto before=bytes;
    for(unsigned rank:{6u,~0u}){rejected=false;try{state.award_race_credits(purse,true,rank);}catch(const std::out_of_range&){rejected=true;}check(rejected && bytes==before,"Invalid rank altered save");}
    purse[1]=~0u;rejected=false;try{state.award_race_credits(purse,true,0);}catch(const std::invalid_argument&){rejected=true;}check(rejected && bytes==before,"Invalid purse altered save");
    std::cout<<"PASS: "<<comparisons<<" original qualifying/final purse comparisons across all 22 series, all ranks, credit caps, save preservation and persistence\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
