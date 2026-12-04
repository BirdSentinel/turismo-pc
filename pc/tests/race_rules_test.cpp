#include "race_rules.hpp"
#include "championship.hpp"
#include <iostream>
#include <cstring>
#include <stdexcept>
#include "../src/GTMAIN/race_setup.h"
using namespace turismo;
extern "C" {extern int g_gtmain_ai_handicap_global_scale,g_gtmain_ai_base_handicap_q12;extern unsigned char g_gtmain_front_tire_grip_mult[4],g_gtmain_event_race_params_tbl[2816];}
extern "C" {
extern char native_drive_aids[5][24];
extern const unsigned char native_ai_drive_source[4][10];
extern RaceSetupBlock reference_ai_setup;
void reference_ai_drive_init();
extern int g_gtmain_tire_temp_max,g_gtmain_tire_temp_cold_min,g_gtmain_tire_temp_warn_thresh,g_gtmain_tire_hot_grip_loss_q12,g_gtmain_tire_warn_grip_loss_q12;
void car_update_tire_wear(CarPhys*);
void car_reset_tires(CarPhys*);
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    std::array<unsigned char,120> saved_aids{};std::memcpy(saved_aids.data(),native_drive_aids,saved_aids.size());
    unsigned ai_cases=0;
    auto verify_ai=[&](const RaceRules& rules){
        reference_ai_setup={};std::memcpy(reference_ai_setup.ai_drive_src,native_ai_drive_source,40);
        const auto& p=rules.parameters();
        std::copy_n(p.begin()+8,4,reference_ai_setup.corner_speed_mult);
        std::copy_n(p.begin()+12,4,reference_ai_setup.brake_grip_mult);
        reference_ai_setup.corner_speed_mult_adds=p[17];reference_ai_drive_init();
        constexpr unsigned groups[]={0,1,1,2,3};
        for(unsigned i=0;i<5;++i)check(std::memcmp(native_drive_aids[i],&reference_ai_setup.ai_drive[groups[i]],24)==0,"Original AI event parameter initialization mismatch");
        ++ai_cases;
    };
    auto old_scale=g_gtmain_ai_handicap_global_scale;auto old_grip=g_gtmain_front_tire_grip_mult[0];
    std::array<signed char,3> order{1,0,2};unsigned variants=0;
    for(unsigned difficulty=0;difficulty<3;++difficulty)for(unsigned course=0;course<8;++course){
        RaceRules rules(difficulty,course);const auto& p=rules.parameters();
        verify_ai(rules);
        check(g_gtmain_ai_handicap_global_scale==5120,"US Arcade base scale");
        check(p[18]==0,"Unexpected Arcade rubber-band mode");
        std::array<CarSlot,3> cars{};for(auto& c:cars){c.phys.lap=1;c.phys.mass=5120;}
        cars[0].phys.course_dist=500*65536;cars[1].phys.course_dist=800*65536;cars[2].phys.course_dist=100*65536;
        rules.update(cars,order,1000*65536);
        int base=p[16]*5120/100;
        check(cars[0].phys.mass==5120,"Catch-up modified player scale");
        check(cars[1].phys.mass==(4096-p[19]*4096/100)*base/4096,"Leading car peak slowdown");
        check(cars[2].phys.mass==(4096+p[22]*4096/100)*base/4096,"Trailing car peak boost");
        cars[2].phys.flags_3a|=0x10;rules.update(cars,order,1000*65536);
        check(cars[2].phys.mass==base,"Boost suppression flag ignored");
        cars[1].phys.finished=1;cars[1].phys.mass=2345;rules.update(cars,order,1000*65536);
        check(cars[1].phys.mass==2345,"Finished AI retuned");
        // A lap seam with only one metre separation must not give peak boost.
        cars[0].phys.lap=2;cars[0].phys.course_dist=0;cars[2].phys.flags_3a=0;cars[2].phys.course_dist=999*65536;
        rules.update(cars,order,1000*65536);check(cars[2].phys.mass==base,"Lap seam treated as a full lap gap");
        ++variants;
    }
    check(g_gtmain_ai_handicap_global_scale==old_scale && g_gtmain_front_tire_grip_mult[0]==old_grip,"Race tuning leaked after scope");
    {RaceRules time_attack(0,0,false);std::array<CarSlot,1> cars{};cars[0].phys.mass=5120;std::array<signed char,1> order{0};
        time_attack.update(cars,order,1000*65536);check(cars[0].phys.mass==5120,"Time Attack modified player scale");}
    unsigned championship_rows=0;
    constexpr unsigned rounds[]={3,3,4,6,5,5,3,3,3,3,1,1,1,1,1,3,5,5,5,1,1,1};
    for(unsigned series=0;series<22;++series)for(unsigned round=0;round<rounds[series];++round){
        {RaceRules rules(ChampionshipRuleSelection{series,round});auto& p=rules.parameters();
            verify_ai(rules);
            check(g_gtmain_ai_handicap_global_scale==4096,"Simulation inherited Arcade scale");
            check(std::equal(p.begin(),p.end(),g_gtmain_event_race_params_tbl+championship_parameter_index(series,round)*32),"Wrong Simulation parameter row");
            std::array<CarSlot,3> cars{};for(auto& car:cars){car.phys.lap=1;car.phys.mass=4096;car.phys.course_dist=500*65536;}
            rules.update(cars,order,1000*65536);
            check(g_gtmain_ai_base_handicap_q12==p[16]*4096/100 && cars[0].phys.mass==4096,"Simulation catchup/player scale");
            check(cars[1].phys.mass==g_gtmain_ai_base_handicap_q12 && cars[2].phys.mass==g_gtmain_ai_base_handicap_q12,"Simulation zero-gap base handicap");
            ++championship_rows;}
        check(g_gtmain_ai_handicap_global_scale==old_scale && g_gtmain_front_tire_grip_mult[0]==old_grip,"Simulation rules leaked state");
    }
    constexpr unsigned char tires[3][7]={{0,0,0,0,0,0,0},{35,25,13,5,10,30,15},{18,25,13,3,10,15,15}};
    check(ai_cases==88 && std::memcmp(saved_aids.data(),native_drive_aids,saved_aids.size())==0,"AI rule coverage or scope restoration");
    for(unsigned handicap=0;handicap<3;++handicap)for(unsigned tire=0;tire<3;++tire){
        RaceRules rules(0,0,false);rules.configure_battle(handicap,tire);
        check(std::equal(std::begin(tires[tire]),std::end(tires[tire]),rules.parameters().begin()+25),"Battle tire preset differs from original");
        check(g_gtmain_tire_temp_max==tires[tire][0]*10000 && g_gtmain_tire_temp_cold_min==-tires[tire][3]*10000,"Tire limits were not initialized");
        if(tire){CarPhys car{};car_reset_tires(&car);
            check(car.w[0].temperature==g_gtmain_tire_temp_cold_min && car.w[0].grip==3687,"Cold starting tire state");
            car.w[0].temperature=0;car.w[1].temperature=g_gtmain_tire_temp_warn_thresh;
            car.w[2].temperature=g_gtmain_tire_temp_max+1;car.w[3].temperature=g_gtmain_tire_temp_cold_min;
            car_update_tire_wear(&car);
            check(car.w[0].grip==4096 && car.w[0].temperature_index==0,"Optimal tire grip");
            check(car.w[1].grip==3482 && car.w[1].temperature_index==64,"Warm tire grip");
            check(car.w[2].grip==3072 && car.w[2].temperature==g_gtmain_tire_temp_max && car.w[2].temperature_index==127,"Hot tire cap and grip");
            check(car.w[3].grip==3687 && car.w[3].temperature_index==-63,"Cold tire grip");
            check((car.flags_3a&4)!=0,"Overheated tire did not request pit");
            {RaceRules nested(0,0,false);check(g_gtmain_tire_temp_max==0,"Nested disabled race inherited wear");}
            check(g_gtmain_tire_temp_max==tires[tire][0]*10000,"Nested race did not restore temperature limits");
        }
        std::array<CarSlot,2> cars{};for(auto& car:cars){car.phys.mass=5120;car.phys.lap=1;}
        cars[0].phys.course_dist=200*65536;
        rules.update_battle(cars,1000*65536);
        int peak=handicap==1?614:handicap==2?819:0;
        check(cars[0].phys.mass==5120 && cars[1].phys.mass==(4096+peak)*5120/4096,"Battle trailing player boost");
        cars[1].phys.flags_3a=0x10;rules.update_battle(cars,1000*65536);
        check(cars[1].phys.mass==5120,"Battle suppression flag ignored");
        cars[1].phys.flags_3a=0;cars[1].phys.course_dist=400*65536;
        rules.update_battle(cars,1000*65536);
        check(cars[1].phys.mass==5120 && cars[0].phys.mass==(4096+peak)*5120/4096,"Battle reversed leader boost");
        cars[0].phys.lap=2;cars[0].phys.course_dist=0;cars[1].phys.course_dist=999*65536;
        rules.update_battle(cars,1000*65536);check(cars[0].phys.mass==5120 && cars[1].phys.mass==5120,"Battle lap seam boost");
        if(handicap){int start=handicap==1?20:10,end=handicap==1?100:20;
            cars[0].phys.lap=1;cars[0].phys.course_dist=(start+end)/2*65536;cars[1].phys.course_dist=0;
            rules.update_battle(cars,1000*65536);check(cars[1].phys.mass==(4096+peak/2)*5120/4096,"Battle interpolated boost");}
    }
    check(g_gtmain_ai_handicap_global_scale==old_scale && g_gtmain_front_tire_grip_mult[0]==old_grip,"Battle rules leaked tuning");
    bool rejected=false;try{RaceRules invalid(ChampionshipRuleSelection{22,0});}catch(const std::out_of_range&){rejected=true;}
    check(rejected && g_gtmain_ai_handicap_global_scale==old_scale && g_gtmain_front_tire_grip_mult[0]==old_grip,"Invalid Simulation rules leaked state");
    std::cout<<"PASS: "<<variants<<" Arcade and "<<championship_rows<<" Simulation parameter rows, catchup scale, player isolation and state restoration\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
