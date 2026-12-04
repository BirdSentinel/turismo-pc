#include "simulation_car_rules.hpp"
#include "../simulation_event_cars.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" {
#include "../../src/GTMENU/car_db.h"
int car_matches_race_filter(const unsigned short*,int,int);
int car_has_fitted_parts(int);
char* g_gtmenu_lightweight_eligible_cars[69]{};
static CarDb* original_table;
CarDb* car_db_get_table(int table){if(table!=13)throw std::runtime_error("Unexpected table");return original_table;}
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");CarDatabase db{std::filesystem::path(argv[1])};
    static_assert(sizeof(CarDbEntry)==424 && offsetof(CarDbEntry,drivetrain)==138 && offsetof(CarDbEntry,flag)==417);
    Bytes table(offsetof(CarDb,entries)+db.row_count(13)*sizeof(CarDbEntry));original_table=reinterpret_cast<CarDb*>(table.data());
    for(unsigned i=1;i<=db.row_count(13);++i)std::memcpy(&original_table->entries[i-1],db.row(13,i).data(),424);
    static_assert(std::size(lightweight_event_cars)==68);
    for(unsigned i=0;i<68;++i)g_gtmenu_lightweight_eligible_cars[i]=const_cast<char*>(lightweight_event_cars[i]);
    unsigned configurations=0,comparisons=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){CarSettings car;auto row=db.row(group,id);std::copy_n(row.begin(),96,car.begin());
        unsigned base=car[0]|((car[1]&15)<<8);if(!base)continue;
        alignas(unsigned short) CarSettings original=car;--base;original[0]=base&255;original[1]=(original[1]&240)|(base>>8);
        for(unsigned field=0;field<5;++field)for(int value=-1;value<=5;++value){
            check(matches_race_filter(db,car,static_cast<RaceCarFilter>(field),value)==bool(car_matches_race_filter(reinterpret_cast<const unsigned short*>(original.data()),field,value)),"Original event filter mismatch");++comparisons;}
        check(has_fitted_race_parts(car)==bool(car_has_fitted_parts(reinterpret_cast<int>(original.data()))),"Original fitted-part check mismatch");++configurations;
    }
    check(configurations==803,"Configuration coverage");
    for(unsigned byte=0;byte<96;++byte){alignas(unsigned short) CarSettings car{};car[byte]=1;
        check(has_fitted_race_parts(car)==bool(car_has_fitted_parts(reinterpret_cast<int>(car.data()))),"Fitted-part slot coverage");}
    bool rejected=false;try{matches_race_filter(db,CarSettings{},RaceCarFilter::Nationality);}catch(const std::exception&){rejected=true;}check(rejected,"Zero base model accepted");
    std::cout<<"PASS: "<<configurations<<" configurations, "<<comparisons<<" original C event-filter comparisons and 96 fitted-part byte checks\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
