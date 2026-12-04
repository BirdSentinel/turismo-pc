#include "license_control.hpp"
#include "race_car_assets.hpp"
#include "race_car_setup.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};RaceCars models(argv[1],system);unsigned cases=0;
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test){auto d=license_definition(system,db,group,test);RaceCourseAssets course(argv[1],d.course_id);
        auto model=models.load(d.car_id,system.course_car_banks.at(d.course_id));CarSlot placed;place_race_car(placed,course,model.model,db.specification(d.car),0,0,0,30,0);
        DrivingLines lines(course);lines.set_car_line(placed.phys,lines.pick(6));for(auto& wheel:placed.phys.w)wheel.surface=0;
        for(unsigned rate:{30u,60u}){
            for(unsigned failure:{4u,5u}){auto car=placed.phys;LicenseControl control(d,course,car);
                if(failure==4)for(auto& wheel:car.w)wheel.surface=2;else car.impact=0x401;
                check(control.update(car,3000,rate)==int(failure) && control.state().state==RACE_CTRL_ABORTED && car.drive_mode==5,"Original offtrack/impact failure");
                auto state=control.state();check(control.update(car,6000,rate)==int(failure) && control.state().time==state.time,"Terminal failure changed");++cases;}
            auto car=placed.phys;
            if(d.mode==1){int minimum=0x7fffffff,maximum=-0x7fffffff;
                for(auto corner:car.edge[car.edge_side]){int dist=course_distance(course,car.course_sector,{corner.x*16,car.pos[2]*16,corner.z*16});if(dist>course.lap_length/2)dist-=course.lap_length;minimum=std::min(minimum,dist);maximum=std::max(maximum,dist);}
                course.gap_points[0]=minimum;course.gap_points[1]=maximum;
                LicenseControl control(d,course,car);car.vel[0]=0x472;car.vel[1]=car.vel[2]=0;
                check(control.update(car,3000,rate)==0,"Stop test accepted excessive velocity");car.vel[0]=0x471;
                auto expected=(3000+(0x471*(rate==60?50:100))/0x472)/3;
                check(control.update(car,3000,rate)==1 && control.state().time==expected && car.drive_mode==5,"Stop test timing/finish mode");++cases;
                car=placed.phys;course.gap_points[1]=maximum-1;LicenseControl overshoot(d,course,car);
                check(overshoot.update(car,3000,rate)==3 && overshoot.state().state==RACE_CTRL_ABORTED,"Stop-zone overrun accepted");++cases;
                car=placed.phys;course.gap_points[1]=maximum;LicenseControl partial(d,course,car);car.w[0].surface=2;std::fill_n(car.vel,3,0);
                check(partial.update(car,3000,rate)==4,"Stop test accepted a wheel offtrack");++cases;
            }else{
                LicenseControl control(d,course,car);auto other_car=placed.phys;LicenseControl other(d,course,other_car);
                if(d.mode==2){control.record_split(1500);control.record_split(2000);control.record_lap(500);check(control.state().time==1500,"Split test recording");car.next_gap_point=0;}
                if(d.mode==3){control.record_lap(2500);control.record_lap(3000);control.record_split(500);check(control.state().time==2500,"Lap test recording");car.lap=d.laps;}
                if(d.mode==4){control.record_target(4,1000);check(control.state().time==0x157529ff,"Wrong oval lap recorded");control.record_target(5,3500);car.lap=5;check(control.oval_distance(car)==car.course_dist,"Initial oval frame distance");}
                check(control.update(car,6000,rate)==0,"License finished before target");
                if(d.mode==2)car.next_gap_point=1;else ++car.lap;
                check(control.update(car,9000,rate)==1 && control.state().state==RACE_CTRL_FINISHED,"License failed to finish at target");
                check(car.drive_mode==(d.mode==2?5:d.mode==3?1:6),"Original license finish driving mode");
                check(other.state().state==RACE_CTRL_RESET && other.state().time==0x157529ff,"License instances leaked state");++cases;
            }
        }
    }
    std::cout<<"PASS: "<<cases<<" original license-control cases at 30/60 Hz, stop zones, splits, laps, oval target, failures and isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
