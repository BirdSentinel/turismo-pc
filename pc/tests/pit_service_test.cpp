#include "ai_controls.hpp"
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include "race_rules.hpp"
#include "wall_collision.hpp"
#include "race_timing.hpp"
#include "championship.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" {extern int g_gtmain_tire_temp_cold_min,g_gtmain_tire_temp_max;extern unsigned short g_gtmain_tire_cold_grip_loss_q12[2];}
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);CarDatabase database(argv[1]);RaceCars models(argv[1],system);
    for(unsigned series=0;series<22;++series){auto definition=championship_definition(system,series);
        for(unsigned round=0;round<definition.rounds.size();++round){RaceRules rules(ChampionshipRuleSelection{series,round});
            std::cout<<"event "<<series<<" round "<<round<<" course "<<system.course_codes[definition.rounds[round].course_id]<<" laps "<<definition.laps<<" tire maximum "<<g_gtmain_tire_temp_max<<'\n';}}
    unsigned courses=0,services=0,failed_drives=0;
    for(unsigned id=0;id<system.course_codes.size() && courses<3;++id){
        RaceCourseAssets course(argv[1],id);DrivingLines lines(course);if(lines.size(4)<10 || !lines.size(3))continue;
        RaceRules rules(0,0,false,false);rules.configure_battle(0,1);
        auto car_id=system.car_index("tspnn");auto asset=models.load(car_id,system.course_car_banks[id]);
        auto specification=database.specification(database.settings("tspnn",0));
        auto headings=lines.pit_headings();check(headings.size()==lines.size(4),"Pit headings missing");
        for(unsigned index=0;index<6;++index)for(int rate:{30,60}){
            CarSlot slot{};place_race_car(slot,course,asset.model,specification,0,0,0,rate,2);auto& car=slot.phys;
            car.idx=index;car.lap=1;car.flags_3a=12;lines.set_car_line(car,lines.pick(6));lines.initialize_pit_car(car,index);
            check(car.f69f==index+3,"Wrong pit stall");
            auto cross=[&](int position){int now=position%course.lap_length,previous=(position-1)%course.lap_length;
                if(now<0)now+=course.lap_length;if(previous<0)previous+=course.lap_length;
                car.course_dist=now;lines.update_pit_state(car,previous,60,rate);
            };
            cross(lines.waypoint(4,0)[5]);check(car.drive_mode==2 && car.line==3,"AI did not enter pit lane");
            auto target=lines.waypoint(4,index+3)[5];car.fwd_speed=100;
            cross(target-0x140000);check(car.drive_mode==3 && car.line==4,"AI did not select its service stall");
            for(auto& wheel:car.w)wheel.temperature=12345;
            cross(target);check(car.timer_0c==rate*5 && car.f7ac==11,"Pit service did not begin with five-second timer");
            car.timer_0c=rate*3;step_body_pose(std::span(&slot,1),rate,false,0,headings);
            car.timer_0c=rate;lines.update_pit_state(car,car.course_dist,60,rate);
            for(auto& wheel:car.w)check(wheel.temperature==g_gtmain_tire_temp_cold_min && wheel.grip==4096-g_gtmain_tire_cold_grip_loss_q12[0] && wheel.heat==0,"Service did not reset tires");
            car.timer_0c=0;cross(target+0x10000);check(car.drive_mode==4 && car.line==3 && !(car.flags_3a&4),"AI did not leave its stall");
            cross(lines.waypoint(4,lines.size(4)-1)[5]);check(car.drive_mode==0 && !(car.flags_3a&8),"AI did not rejoin racing");
            ++services;
        }
        ++courses;
    }
    check(courses==3 && services==36,"Insufficient pit lane coverage");
    for(unsigned series:{19u,20u,21u}){
        auto definition=championship_definition(system,series);auto id=definition.rounds[0].course_id;
        RaceCourseAssets course(argv[1],id);DrivingLines lines(course);RaceRules rules(ChampionshipRuleSelection{series,0});
        auto car_id=system.car_index("tspnn");auto asset=models.load(car_id,system.course_car_banks[id]);
        auto specification=database.specification(database.settings("tspnn",0));auto headings=lines.pit_headings();
        // Actual endurance parameters and initially cold tires. All movement,
        // tire wear, pit requests and service timing come from native physics.
        CarSlot driven{};place_race_car(driven,course,asset.model,specification,0,0,0,30,2);
        auto& car=driven.phys;auto cars=std::span(&driven,1);lines.set_car_line(car,lines.pick(6));lines.initialize_pit_car(car,0);
        RaceTiming timing(30,definition.laps,false,&lines);unsigned service_start=0,service_end=0;bool tires_reset=false,rejoined=false;int prior_mode=-1;
        unsigned wall_hits=0,stops=0,driven_frames=0;
        for(unsigned frame=1;frame<=400000 && !car.finished;++frame){
            driven_frames=frame;
            prepare_car_forces(cars,false);auto input=apply_ai_input(car,lines,0,0,timing.elapsed_ms()*3,definition.laps);
            auto deltas=integrate_car_forces(cars,std::span(&input,1));advance_course_collisions(course,cars,deltas,false);
            if(car.collision_flags)++wall_hits;
            std::array<WheelContactSample,4> contacts;sample_wheel_contacts(course,cars,contacts);
            step_body_pose(cars,30,false,0,headings);int previous=car.course_dist;timing.update(course,cars);
            lines.update_pit_state(car,previous,definition.laps,30);
            if(car.drive_mode!=prior_mode){std::cout<<system.course_codes[id]<<" frame "<<frame<<" mode "<<int(car.drive_mode)<<" speed "<<car.fwd_speed<<" lap "<<car.lap<<" distance "<<car.course_dist<<'\n';prior_mode=car.drive_mode;}
            if(car.timer_0c==150){++stops;if(!service_start)service_start=frame;}
            if(service_start && car.timer_0c==30){tires_reset=true;for(auto& wheel:car.w)check(wheel.temperature==g_gtmain_tire_temp_cold_min,"Driven service did not replace tires");}
            if(service_start && !service_end && !car.timer_0c)service_end=frame;
            if(service_end && car.drive_mode==0 && !(car.flags_3a&8) && car.fwd_speed>10000)rejoined=true;
        }
        if(!(service_start && service_end-service_start==150 && tires_reset && rejoined)){
            ++failed_drives;std::cout<<"FAILED driven pit: "<<system.course_codes[id]<<'\n';
            for(unsigned n=0;n<lines.size(4);++n){auto p=lines.waypoint(4,n);std::cout<<"pit "<<n<<" x "<<p[1]<<" y "<<p[2]<<" distance "<<p[5]<<'\n';}
        }
        check(car.finished && timing.laps().size()==definition.laps,"Endurance AI did not finish all laps");
        std::cout<<"Completed "<<system.course_codes[id]<<": "<<definition.laps<<" laps, "<<stops<<" pit services, "<<driven_frames<<" physics frames, "<<driven.finish_time<<" ms\n";
    }
    check(failed_drives==0,"AI did not complete driven pit stop");
    std::cout<<"PASS: "<<services<<" marker sequences plus all three endurance distances with natural tire wear, original AI and pit service\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}




