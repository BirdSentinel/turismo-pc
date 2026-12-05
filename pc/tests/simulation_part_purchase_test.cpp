#include "simulation_state.hpp"
#include "simulation_shop.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace turismo;
namespace {
#include "../generated/native/simulation_part_inventory.hpp"
CarSettings reference;const CarDatabase* database;unsigned money;Bytes weight_table;
}
extern "C" {
char g_gtmenu_owned_parts_bitfield[1064];int g_gtmenu_tune_selected_part_ptr;signed char g_gtmenu_part_already_owned;
int buy_part();void put_on_part(void*);
void* garage_get_car(int){return reference.data();}int garage_get_current_car(){return 0;}
int get_racing_mod_color_us(){return 1;}
int get_player_credits_us(){return money;}void set_player_credits_us(int value){money=value;}
#ifdef _MSC_VER
long long __divdi3(long long a,long long b){return a/b;}
#endif
// GCC/Clang on i686: libgcc's __divdi3 is the same routine, and a local
// definition would recurse because `a/b` itself compiles to __divdi3.
int car_part_slot_ptr(int owned,int type){return owned+inventory_offsets[type-15];}
void* car_db_get_table(int type){if(type!=25)throw std::runtime_error("Unexpected reference table");return weight_table.data();}
void* crt_memcpy(void* p,const void* source,unsigned n){return std::memcpy(p,source,n);}
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void put(Bytes& state,unsigned at,unsigned value,unsigned size){for(unsigned i=0;i<size;++i)state[at+i]=value>>(8*i);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");CarDatabase db{std::filesystem::path(argv[1])};database=&db;
    weight_table.resize(24+db.row_count(25)*20);for(unsigned id=1;id<=db.row_count(25);++id){auto row=db.row(25,id);std::copy(row.begin(),row.end(),weight_table.begin()+24+(id-1)*20);}
    unsigned checked=0,installed=0,stored=0,rejected=0;
    for(unsigned base=1;base<=db.row_count(13);++base){CarSettings car{};car[0]=base&255;car[1]=base>>8;
        for(unsigned type=15;type<=35;++type){auto offers=simulation_shop_parts(db,car,type);
        // Brake controllers are selected by their dedicated detail pages.
        if(type==17)for(unsigned id=1;id<=db.row_count(17);++id){auto row=db.row(17,id);if((row[10]|(unsigned(row[11])<<8))==base && row[8]!=255 && simulation_part_price(db,17,id))offers.push_back({17,id,simulation_part_price(db,17,id)});}
        for(const auto& offer:offers)for(unsigned scenario=0;scenario<3;++scenario){
            Bytes state(46048);SimulationState game(state);game.enter();put(state,90,1,2);put(state,88,0,2);put(state,68,scenario==1?0:1000000,4);std::copy(car.begin(),car.end(),state.begin()+492);
            if(scenario==2)std::fill_n(state.begin()+10092,1061,255);
            reference=car;unsigned packed=(reference[0]|(unsigned(reference[1])<<8))-1;reference[0]=packed&255;reference[1]=packed>>8;money=game.credits();std::memcpy(g_gtmenu_owned_parts_bitfield,state.data()+10092,1064);
            struct Request {unsigned char padding[9]{};unsigned char type;unsigned short id;const unsigned char* data;} request{};
            request.type=type;request.id=offer.id-1;request.data=db.row(type,offer.id).data();g_gtmenu_tune_selected_part_ptr=reinterpret_cast<int>(&request);
            for(unsigned attempt=0;attempt<2;++attempt){auto before=state;int expected=buy_part();auto actual=game.buy_part(db,type,offer.id,1);
                check(int(actual)==expected,"Purchase status differs from original");auto expected_car=reference;unsigned value=(expected_car[0]|(unsigned(expected_car[1])<<8))+1;expected_car[0]=value&255;expected_car[1]=value>>8;
                check(game.car(0)==expected_car && game.credits()==money,"Purchase car or credits differs from original");
                check(std::equal(state.begin()+10092,state.begin()+11156,reinterpret_cast<unsigned char*>(g_gtmenu_owned_parts_bitfield)),"Ownership differs from original");
                if(expected>=2){check(state==before,"Failed purchase mutated save");++rejected;}else if(expected==1)++installed;else ++stored;++checked;
            }
            if(game.owns_part(db,type,offer.id) && type!=15 && type!=21 && type!=25 && type!=28 && type!=30){put_on_part(reference.data());check(game.fit_part(db,type,offer.id),"Owned part refused installation");auto expected=reference;unsigned value=(expected[0]|(unsigned(expected[1])<<8))+1;expected[0]=value&255;expected[1]=value>>8;check(game.car(0)==expected,"Fitting differs from original");}
            Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(state));check(SimulationState(loaded).car(0)==game.car(0),"Tuning save roundtrip");
        }}
    }
    bool progression=false;
    for(unsigned base=1;base<=db.row_count(13) && !progression;++base){CarSettings car{};car[0]=base&255;car[1]=base>>8;unsigned stages[3]{};
        for(auto offer:simulation_shop_parts(db,car,25)){auto stage=db.row(25,offer.id)[1];if(stage<3)stages[stage]=offer.id;}
        auto racing=simulation_shop_parts(db,car,30);if(!stages[0] || !stages[1] || !stages[2] || racing.empty())continue;
        Bytes state(46048);SimulationState game(state);game.enter();put(state,90,1,2);put(state,88,0,2);put(state,68,1000000,4);std::copy(car.begin(),car.end(),state.begin()+492);
        check(!game.fit_part(db,26,1),"Unowned part installed");
        for(unsigned id:stages)check(game.buy_part(db,25,id)==PartPurchase::Installed,"Weight progression failed");
        check(game.buy_part(db,30,racing.front().id,1)==PartPurchase::Installed && game.car(0)[24]==0 && game.car(0)[25]==0,"Race modification did not replace weight reduction");
        auto before=state;check(game.buy_part(db,25,stages[0])==PartPurchase::RacingModified && state==before,"Weight reduction accepted on racing modification");progression=true;
    }
    check(progression,"Missing weight/race progression fixture");
    check(stored && installed && rejected,"Missing purchase outcomes");std::cout<<"PASS: "<<checked<<" original purchase comparisons; "<<stored<<" stored, "<<installed<<" installed, "<<rejected<<" rejected; fitting and save roundtrips\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
