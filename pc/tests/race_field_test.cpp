#include "ai_controls.hpp"
#include "opponents.hpp"
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include "race_standings.hpp"
#include "race_timing.hpp"
#include "race_rules.hpp"
#include "wall_collision.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system(argv[1]);CarDatabase database(argv[1]);RaceCars models(argv[1],system);
    unsigned frames=0,contacts=0,finishes=0;
    for(unsigned difficulty=0;difficulty<3;++difficulty)for(unsigned circuit=0;circuit<8;++circuit){
        RaceRules rules(difficulty,circuit);
        ArcadeRaceSelection selection{};selection.course=circuit;auto request=resolve_race(system,selection);
        RaceCourseAssets course(argv[1],request.course_id);DrivingLines lines(course);
        auto lineup=select_arcade_opponents(system,request.car_id,0,circuit,0x12345678);
        std::array<CarSlot,6> cars{};
        for(unsigned i=0;i<6;++i){auto id=i?lineup.entries[i-1].car_id:request.car_id;
            auto asset=models.load(id,system.course_car_banks[request.course_id]);
            auto spec=database.specification(database.settings(system.car_codes.at(id),3));
            place_race_car(cars[i],course,asset.model,spec,i?i-1:5,0,0,30,2);
            cars[i].phys.idx=static_cast<unsigned char>(i);lines.set_car_line(cars[i].phys,lines.pick(6));
        }
        reset_car_collisions();RaceStandings standings(cars);RaceTiming timing(30,2,false,&lines);
        for(unsigned frame=0;frame<18060;++frame){bool countdown=frame<60;
            prepare_car_forces(cars,countdown);std::array<PhysicsControls,6> controls;
            for(unsigned i=0;i<6;++i)controls[i]=apply_ai_input(cars[i].phys,lines,i,countdown?90-frame:0,timing.elapsed_ms()*3,2);
            auto deltas=integrate_car_forces(cars,controls);advance_course_collisions(course,cars,deltas,countdown,true);
            for(auto& slot:cars)if(slot.phys.collision_flags&2)++contacts;
            std::array<WheelContactSample,24> samples;sample_wheel_contacts(course,cars,samples);
            step_body_pose(cars,30,countdown,0);standings.update(cars);if(!countdown)timing.update(course,cars);++frames;
            rules.update(cars,standings.order(),course.lap_length);
            bool done=true;unsigned rank_mask=0;
            for(auto& slot:cars){done&=slot.phys.finished!=0;check(slot.phys.rank>=1 && slot.phys.rank<=6,"Invalid live rank");rank_mask|=1u<<slot.phys.rank;}
            check(rank_mask==126,"Duplicate live ranks");if(done)break;
        }
        unsigned complete=0;for(auto& slot:cars)if(slot.phys.finished){++complete;++finishes;}
        std::cout<<difficulty<<'/'<<request.course_code<<": "<<complete<<"/6 finished, "<<timing.elapsed_ms()<<" ms\n";
        check(complete==6,"Field failed to complete two laps within ten minutes");
    }
    check(contacts>0,"Multi-car test did not exercise collisions");
    std::cout<<"PASS: "<<finishes<<" two-lap finishes, "<<frames<<" field frames, "<<contacts<<" car contact frames across eight Arcade courses\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
