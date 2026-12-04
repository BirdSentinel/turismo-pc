#include "ai_controls.hpp"
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include "wall_collision.hpp"
#include "race_timing.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system(argv[1]);CarDatabase database(argv[1]);RaceCars models(argv[1],system);
    unsigned steering=0,frames=0;
    for(unsigned circuit=0;circuit<8;++circuit){try{
        ArcadeRaceSelection selection{};selection.course=circuit;
        auto request=resolve_race(system,selection);RaceCourseAssets course(argv[1],request.course_id);DrivingLines lines(course);
        auto asset=models.load(request.car_id,system.course_car_banks[request.course_id]);
        auto specification=database.specification(database.settings(request.car_code,3));
        CarSlot slot{};place_race_car(slot,course,asset.model,specification,0,0,0,30,2);
        check(slot.phys.state==2 && slot.phys.cfg.transmission==0,"Original AI control/automatic transmission mode");
        auto& car=slot.phys;auto cars=std::span(&slot,1);lines.set_car_line(car,lines.pick(6));
        std::array<int,3> origin{car.pos[0],car.pos[1],car.pos[2]};
        std::int64_t max_movement=0;
        RaceTiming timing(30,2,false,&lines);
        for(int frame=0;frame<9060 && !car.finished;++frame){bool countdown=frame<60;
            prepare_car_forces(cars,countdown);
            auto controls=apply_ai_input(car,lines,0,countdown?90-frame:0,timing.elapsed_ms()*3,2);
            check(car.throttle>=0 && car.throttle<=4096,"AI throttle outside range");
            auto deltas=integrate_car_forces(cars,std::span(&controls,1));
            advance_course_collisions(course,cars,deltas,countdown);
            std::array<WheelContactSample,4> contacts;sample_wheel_contacts(course,cars,contacts);
            step_body_pose(cars,30,countdown,0);
            if(!countdown)timing.update(course,cars);
            max_movement=std::max(max_movement,std::abs(std::int64_t(car.pos[0])-origin[0])+std::abs(std::int64_t(car.pos[1])-origin[1]));
            if(countdown)check(car.pos[0]==origin[0] && car.pos[1]==origin[1],"AI countdown moves car");
            if(car.steer_angle)++steering;++frames;
        }
        check(max_movement>100000,"AI failed to drive from grid");
        check(car.course_sector<course.blocks.size(),"AI left course sector catalog");
        std::cout<<request.course_code<<" distance "<<car.course_dist<<" speed "<<car.fwd_speed<<'\n';
        check(car.finished && timing.laps().size()==2,"AI failed to finish two laps within five minutes");
        for(const auto& lap:timing.laps())check(lap.lap_ms>10000,"Implausibly short AI lap");
    }catch(const std::exception& e){throw std::runtime_error("Circuit "+std::to_string(circuit)+": "+e.what());}}
    check(steering>100,"AI did not steer after start grace period");
    std::cout<<"PASS: "<<frames<<" original AI control/physics frames on eight Arcade courses; "<<steering<<" steering frames\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
