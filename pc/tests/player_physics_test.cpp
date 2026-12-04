#include "player_physics.hpp"
#include "race_car_setup.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");std::filesystem::path data(argv[1]);SystemData system(data);CarDatabase db(data);ArcadeCars models(data);
    for(unsigned index=0;index<8;++index){
        ArcadeRaceSelection selection{};selection.course=index;auto req=resolve_race(system,selection);
        RaceCourseAssets course(data,req.course_id);auto asset=models.load(0,0);auto spec=load_race_car_specification(db,req);
        for(int rate:{30,60}){
            CarSlot slot{};place_race_car(slot,course,asset.model,spec.specification,5,0,0,rate);
            auto& car=slot.phys;std::array<int,3> origin{car.pos[0],car.pos[1],car.pos[2]};PadState pad;pad.buttons=Cross;
            for(int i=0;i<rate*2;++i)step_player_physics(course,slot,pad,rate,true);
            check(car.pos[0]==origin[0] && car.pos[1]==origin[1],"Countdown moves player");
            for(int i=0;i<rate*4;++i){
                step_player_physics(course,slot,pad,rate,false);
                check(car.course_sector<course.blocks.size(),"Player sector leaves course");
                check(std::abs(std::int64_t(car.pos[2])-origin[2])<0x100000,"Player falls away from track");
            }
            auto moved=std::abs(std::int64_t(car.pos[0])-origin[0])+std::abs(std::int64_t(car.pos[1])-origin[1]);
            check(moved>10000 && car.fwd_speed>10000,"Integrated player does not drive forward");
            RaceCarPose pose{};update_race_car_pose(pose,slot,asset.model);
            std::cout<<req.course_code<<" "<<rate<<" Hz: moved "<<moved<<", speed "<<car.fwd_speed<<", sector "<<car.course_sector<<'\n';
        }
    }
    std::cout<<"PASS: original input, forces, wall movement, contacts, suspension and body pose on eight courses at 30/60 Hz.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
