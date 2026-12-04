#include "ai_controls.hpp"
#include "championship.hpp"
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include "race_rules.hpp"
#include "race_timing.hpp"
#include "wall_collision.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" int g_gtmain_tire_temp_cold_min;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);CarDatabase database(argv[1]);RaceCars models(argv[1],system);
    unsigned total_frames=0,total_stops=0,total_contacts=0;
    for(unsigned series:{19u,20u,21u}){
        auto event=championship_definition(system,series);auto course_id=event.rounds[0].course_id;
        RaceCourseAssets course(argv[1],course_id);DrivingLines lines(course);auto headings=lines.pit_headings();
        RaceRules rules(ChampionshipRuleSelection{series,0});auto player=system.car_index("tspnn");
        auto opponents=select_championship_opponents(system,series,player,0,0x12345678);
        auto settings=championship_opponent_settings(system,database,series,opponents);
        std::array<CarSlot,6> cars{};
        for(unsigned i=0;i<6;++i){auto id=i?opponents[i-1].car_id:player;
            auto asset=models.load(id,system.course_car_banks[course_id]);
            auto specification=database.specification(i?settings[i-1]:database.settings("tspnn",0));
            place_race_car(cars[i],course,asset.model,specification,i?i-1:5,0,0,30,2);
            cars[i].car_index=id;cars[i].phys.idx=i;lines.set_car_line(cars[i].phys,lines.pick(6));lines.initialize_pit_car(cars[i].phys,i);
        }
        reset_car_collisions();RaceStandings standings(cars);RaceTiming timing(30,event.laps,true,&lines);
        std::array<unsigned,6> service_start{},stops{},resets{},completed{};unsigned frames=0;
        for(unsigned frame=1;frame<=400000;++frame){
            frames=frame;bool countdown=timing.begin_frame();prepare_car_forces(cars,countdown);
            std::array<PhysicsControls,6> controls;for(unsigned i=0;i<6;++i)controls[i]=apply_ai_input(cars[i].phys,lines,i,timing.countdown_frames(),timing.elapsed_ms()*3,event.laps);
            auto deltas=integrate_car_forces(cars,controls);advance_course_collisions(course,cars,deltas,countdown,true);
            for(auto& slot:cars)if(slot.phys.collision_flags&2)++total_contacts;
            std::array<WheelContactSample,24> samples;sample_wheel_contacts(course,cars,samples);
            step_body_pose(cars,30,countdown,0,headings);standings.update(cars);
            std::array<int,6> previous{};for(unsigned i=0;i<6;++i)previous[i]=cars[i].phys.course_dist;
            timing.update(course,cars);
            if(!timing.countdown_seconds())for(unsigned i=0;i<6;++i)lines.update_pit_state(cars[i].phys,previous[i],event.laps,30);
            rules.update(cars,standings.order(),course.lap_length);
            bool done=true;unsigned ranks=0;
            for(unsigned i=0;i<6;++i){auto& car=cars[i].phys;done&=car.finished!=0;
                check(car.rank>=1 && car.rank<=6,"Invalid endurance rank");ranks|=1u<<car.rank;
                if(car.timer_0c==150){check(!service_start[i],"Overlapping pit service");service_start[i]=frame;++stops[i];}
                if(service_start[i] && car.timer_0c==30){for(auto& tire:car.w)check(tire.temperature==g_gtmain_tire_temp_cold_min,"Field pit tires not reset");++resets[i];}
                if(service_start[i] && !car.timer_0c){check(frame-service_start[i]==150,"Wrong field pit duration");service_start[i]=0;++completed[i];}
            }
            check(ranks==126,"Duplicate endurance ranks");if(done)break;
        }
        std::array<unsigned,6> laps{};for(auto& lap:timing.laps())++laps[lap.car];
        unsigned event_stops=0;
        for(unsigned i=0;i<6;++i){auto& car=cars[i];
            std::cout<<system.course_codes[course_id]<<" car "<<i<<" "<<system.car_codes[car.car_index]<<" laps "<<laps[i]<<" stops "<<stops[i]<<" finish "<<car.finish_time<<" mode "<<int(car.phys.drive_mode)<<'\n';
            check(car.phys.finished && laps[i]==event.laps && car.finish_time!=0xffffffffu,"Endurance field did not finish");
            check(stops[i]==resets[i] && stops[i]==completed[i],"Incomplete field pit service");event_stops+=stops[i];
        }
        check(event_stops>0,"Field did not exercise pit service");total_stops+=event_stops;total_frames+=frames;
    }
    check(total_contacts>0,"Field did not exercise car collisions");
    std::cout<<"PASS: 18 endurance finishes, "<<total_frames<<" field frames, "<<total_stops<<" pit services, "<<total_contacts<<" contact frames\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
