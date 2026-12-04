#include "championship.hpp"
#include "simulation_state.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
struct ReferenceState {int credits;char padding[0x4064];unsigned char best[22];};
struct PrizeTable {int before;int* purse;int after[2];int* prizes;int tail;};
static_assert(sizeof(PrizeTable)==24 && offsetof(ReferenceState,best)==0x4068);
extern "C" {
ReferenceState g_gtmain_player_credits{};
alignas(PrizeTable) char g_gtmain_champ_event_table[22*sizeof(PrizeTable)]{};
int g_gtmain_champ_overall_place=0,next_exe=0,g_gtmain_active_series_or_license_class=0,g_gtmain_is_single_race_flag=0;
char g_gtmain_player_finish_rank=0;
unsigned prize_seed=0;bool garage_accepts=false;std::string selected_prize;
unsigned timer_seed_west(){return prize_seed;}
int garage_add_car_west(char* code){selected_prize=code;return garage_accepts?1:0;}
unsigned menu_calls=0;std::array<int,5> menu{};
void prize_result_menu(int final,int rank,int amount,int total,int flags){++menu_calls;menu={final,rank,amount,total,flags};}
void award_race_prize();
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned comparisons=0;
    Bytes initial(46048,0xa5);std::fill_n(initial.begin()+72,4,0);SimulationState(initial).enter();
    for(unsigned series=0;series<22;++series){auto definition=championship_definition(system,series);std::array<int,9> purse;
        std::copy(definition.purse.begin(),definition.purse.end(),purse.begin());reinterpret_cast<PrizeTable*>(g_gtmain_champ_event_table)[series]={0,purse.data(),{},nullptr,0};
        for(unsigned rank=0;rank<6;++rank)for(unsigned previous=0;previous<7;++previous)for(unsigned credits:{0u,1999999999u,2000000000u})for(unsigned unlock=0;unlock<8;++unlock)for(unsigned single=0;single<2;++single){
            auto bytes=initial;std::memcpy(bytes.data()+68,&credits,4);
            for(unsigned i=0;i<3;++i)bytes[16556+i]=(unlock&(1u<<i))?1:2;
            bytes[16556+series]=static_cast<unsigned char>(previous);
            std::memcpy(&g_gtmain_player_credits,bytes.data()+68,sizeof(ReferenceState));auto expected=bytes;
            g_gtmain_active_series_or_license_class=series;g_gtmain_is_single_race_flag=single;
            g_gtmain_champ_overall_place=single?(rank+1)%6:rank;g_gtmain_player_finish_rank=static_cast<char>(single?rank:(rank+1)%6);
            next_exe=0;menu_calls=0;award_race_prize();
            auto award=SimulationState(bytes).award_championship_result(definition.purse,series,rank);
            std::memcpy(expected.data()+68,&g_gtmain_player_credits,sizeof(ReferenceState));
            check(bytes==expected,"Original championship credit/trophy mutation mismatch");
            check(award.total==unsigned(g_gtmain_player_credits.credits) && award.credited==award.total-credits,"Incorrect actual championship prize amount");
            check(award.best_place==g_gtmain_player_credits.best[series] && award.winner==(rank==0) && award.ending==(next_exe!=0),"Original trophy/winner/ending mismatch");
            check(menu_calls==(award.credited?1u:0u),"Original zero-prize presentation differs");
            if(menu_calls)check(menu==std::array<int,5>{1,int(rank),int(award.credited),int(award.total),rank==0?1:0},"Original championship prize presentation mismatch");
            if(!single && !unlock && !previous){auto save=pack_game_save(bytes);Bytes loaded(46048);unpack_game_save(loaded,save);
                check(std::equal(bytes.begin()+16556,bytes.begin()+16578,loaded.begin()+16556) && SimulationState(loaded).credits()==award.total,"Prize/trophy save roundtrip");}
            ++comparisons;
        }
    }
    auto bytes=initial;SimulationState state(bytes);std::array<unsigned,9> purse{};auto before=bytes;
    for(auto invalid:std::array<std::array<unsigned,2>,3>{{{22,0},{0,6},{~0u,~0u}}}){bool rejected=false;try{state.award_championship_result(purse,invalid[0],invalid[1]);}catch(const std::out_of_range&){rejected=true;}check(rejected && before==bytes,"Invalid championship result changed save");}
    purse[7]=~0u;bool rejected=false;try{state.award_championship_result(purse,0,0);}catch(const std::invalid_argument&){rejected=true;}check(rejected && before==bytes,"Invalid championship prize changed save");
    CarDatabase db(argv[1]);unsigned combined=0;
    for(unsigned series=0;series<22;++series){auto definition=championship_definition(system,series);std::array<int,9> cash;std::copy(definition.purse.begin(),definition.purse.end(),cash.begin());
        std::vector<int> prizes;for(const auto& code:definition.prize_cars)prizes.push_back(reinterpret_cast<int>(code.c_str()));prizes.push_back(0);
        reinterpret_cast<PrizeTable*>(g_gtmain_champ_event_table)[series]={0,cash.data(),{},prizes.data(),0};
        for(unsigned rank=0;rank<6;++rank)for(unsigned seed:{0u,1u,2u,3u,17u,12345u,0x80000000u,0xffffffffu})for(unsigned count:{0u,99u,100u})for(unsigned credits:{10000u,2000000000u}){
            auto actual=initial;std::memcpy(actual.data()+68,&credits,4);actual[90]=static_cast<unsigned char>(count);actual[91]=0;
            std::memcpy(&g_gtmain_player_credits,actual.data()+68,sizeof(ReferenceState));auto expected=actual;
            g_gtmain_active_series_or_license_class=series;g_gtmain_is_single_race_flag=definition.rounds.size()==1;
            g_gtmain_champ_overall_place=rank;g_gtmain_player_finish_rank=static_cast<char>(rank);
            prize_seed=seed;garage_accepts=count<100;selected_prize.clear();next_exe=0;menu_calls=0;award_race_prize();
            std::memcpy(expected.data()+68,&g_gtmain_player_credits,sizeof(ReferenceState));
            unsigned paint_seed=seed^0x9e3779b9u;bool granted=false;
            // Garage mutation has its own original-C reference test. Here the
            // original award routine independently selects which car to grant.
            if(!selected_prize.empty())granted=SimulationState(expected).grant_prize_car(system,db,selected_prize,paint_seed);
            auto award=SimulationState(actual).award_championship(system,db,series,rank,seed,paint_seed);
            check(actual==expected && award.car==selected_prize && award.car_added==granted,"Combined award selection/garage/state mismatch");
            check(award.result.ending==(next_exe!=0) && award.show_menu()==(menu_calls!=0),"Combined ending/menu condition mismatch");
            check(award.flags()==((rank==0?1u:0u)|(granted?2u:0u)),"Combined prize flags mismatch");
            if(menu_calls)check(menu==std::array<int,5>{1,int(rank),int(award.result.credited),int(award.result.total),int(award.flags())},"Combined original prize presentation mismatch");
            ++combined;
        }
    }
    auto invalid_system=system;invalid_system.car_codes.clear();auto unchanged=initial;
    rejected=false;try{SimulationState(unchanged).award_championship(invalid_system,db,0,0,0,0);}catch(const std::exception&){rejected=true;}
    check(rejected && unchanged==initial,"Failed prize lookup partially committed championship rewards");
    // Endurance win path on the original US tables: the final purse pays the
    // race prize, the event bonus is zero, the event's prize car is granted
    // and the win, credits and car survive a save/load roundtrip.
    struct EnduranceWin {unsigned series,race_prize;const char* car;};
    for(auto expected:{EnduranceWin{19,300000,"t-plr"},EnduranceWin{20,150000,"n-15r"},EnduranceWin{21,150000,"n-33n"}}){
        auto bytes=initial;unsigned credits=10000;std::memcpy(bytes.data()+68,&credits,4);bytes[90]=1;bytes[91]=0;
        SimulationState game(bytes);auto definition=championship_definition(system,expected.series);
        auto race=game.award_race_credits(definition.purse,true,0);
        auto award=game.award_championship(system,db,expected.series,0,7,11);
        check(race.amount==expected.race_prize && award.result.credited==0 && award.result.winner && !award.result.ending && !award.show_menu(),"Endurance win credits/presentation mismatch");
        check(award.car==expected.car && award.car_added && game.car_count()==2 && bytes[16556+expected.series]==1,"Endurance prize car/trophy mismatch");
        auto stock=db.settings(expected.car,0);auto granted=game.car(1);
        check(granted[0]==stock[0] && (granted[1]&15)==(stock[1]&15) && std::equal(granted.begin()+2,granted.end(),stock.begin()+2),"Endurance prize car settings mismatch");
        Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(bytes));SimulationState restored(loaded);
        check(restored.credits()==credits+expected.race_prize && restored.car_count()==2 && restored.car(1)==granted && loaded[16556+expected.series]==1,"Endurance win not persisted");
    }
    std::cout<<"PASS: endurance 19-21 win path: race prize, zero event bonus, original prize car, trophy and save roundtrip\n";
    std::cout<<"PASS: "<<combined<<" combined original prize selections, garage-capacity cases, capped presentation and atomic failure\n";
    std::cout<<"PASS: "<<comparisons<<" original championship award comparisons: 22 series, ranks, previous trophies, credit caps, prerequisites, single/multi-race results and save persistence\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
