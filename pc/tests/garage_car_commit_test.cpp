#include "owned_part_choices.hpp"
#include "car_setup_values.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/save output");CarDatabase db{std::filesystem::path(argv[1])};Bytes state(46048);SimulationState game(state);game.enter();
    auto supra=db.settings("tspnn",0);unsigned template_id=0;for(unsigned i=1;i<=db.row_count(0);++i){auto row=db.row(0,i);if(row[0]==supra[0] && (row[1]&15)==(supra[1]&15)){template_id=i;break;}}
    check(template_id!=0,"Missing session car fixture");game.buy_car(db,template_id,0,100);game.buy_car(db,2,0,100);game.select_car(0);
    std::fill_n(state.begin()+10092,1064,255);auto original=game.car(0),updated=original;
    check(fit_owned_part(db,game,updated,33,3),"Fit full suspension");auto sliders=car_setup_values(db,updated,CarSetupKind::SpringRate);std::vector<short> chosen;
    for(auto& row:sliders)chosen.push_back(row.min+1);apply_car_setup_values(db,updated,CarSetupKind::SpringRate,chosen);updated[93]=!updated[93];
    game.select_car(1);auto before=state;check(game.commit_car_settings(db,0,original,updated),"Commit session to its original garage slot");
    check(game.car(0)==updated && game.current_car()==1,"Session committed to currently selected/wrong car");
    for(unsigned i=0;i<state.size();++i)if(i<492 || i>=588)check(state[i]==before[i],"Session changed inventory, money, price, other cars or records");
    before=state;check(!game.commit_car_settings(db,0,original,original) && state==before,"Stale session overwrote newer car settings");
    check(!game.commit_car_settings(db,100,updated,updated) && state==before,"Missing garage slot accepted");
    for(unsigned kind=0;kind<3;++kind){auto invalid=updated;if(kind==0)invalid[0]^=1;else if(kind==1)invalid[1]^=16;else invalid[40]=invalid[41]=255;
        bool rejected=false;try{game.commit_car_settings(db,0,updated,invalid);}catch(const std::exception&){rejected=true;}check(rejected && state==before,"Invalid session partially changed save");}
    std::filesystem::create_directories(argv[2]);auto path=std::filesystem::path(argv[2])/"session.sav";write_game_save(path,state);
    Bytes restored(46048);check(load_game_save(path,restored),"Reload committed save");SimulationState loaded(restored);
    check(loaded.car(0)==updated && loaded.car(1)==game.car(1) && loaded.current_car()==1 && loaded.credits()==game.credits(),"Session changes lost across save/reload");
    check(db.specification(loaded.car(0))==db.specification(updated),"Reloaded session physics differs");
    std::cout<<"PASS: fitted parts, spring tuning and transmission survive original-slot commit and disk save/reload; stale/missing/invalid sessions are atomic and unrelated save bytes remain unchanged\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
