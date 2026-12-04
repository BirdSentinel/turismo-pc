#include "dynamics.hpp"
#include "race_car_setup.hpp"
#include <iostream>
#include <stdexcept>
extern "C" void car_update_local_velocities(CarSlot*,int);
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");const std::filesystem::path data(argv[1]);
    SystemData system(data);CarDatabase db(data);ArcadeCars models(data);ArcadeRaceSelection selection{};
    auto req=resolve_race(system,selection);RaceCourseAssets course(data,req.course_id);auto asset=models.load(0,0);
    auto spec=load_race_car_specification(db,req);
    std::array<CarSlot,2> cars{};CarSlot isolated{};
    auto initialize=[&](CarSlot& slot){
        place_race_car(slot,course,asset.model,spec.specification,5,0,0);
        auto& car=slot.phys;car.throttle_pedal=car.throttle=4096;car.clutch_state=1;
        car.fwd_speed=car.axle_fwd_speed[0]=car.axle_fwd_speed[1]=50000;
        for(unsigned j=0;j<3;++j)car.vel[j]=int(std::int64_t(car.axis_x[j])*50000/4096);
        car.engine_speed=int(std::int64_t(car.cfg.gear_ratio[1])*50000/4096);car.rpm=short(car.engine_speed*60/4096);
    };
    initialize(cars[0]);initialize(cars[1]);initialize(isolated);
    std::array<PhysicsControls,2> controls={PhysicsControls{0,1,0,0},PhysicsControls{0,1,0,0}};
    cars[1].phys.throttle=0;
    auto pair_delta=step_car_forces(cars,controls);
    auto single_delta=step_car_forces(std::span(&isolated,1),std::span(controls).first(1));
    check(pair_delta[0]==single_delta[0] && cars[0].phys.engine_speed==isolated.phys.engine_speed,"Multi-car workspace independence");
    check(cars[0].phys.vel[0]!=cars[1].phys.vel[0] || cars[0].phys.vel[1]!=cars[1].phys.vel[1],"Independent throttle changes forces");
    car_update_local_velocities(cars.data(),2);
    auto start=cars[0].phys.fwd_speed;
    for(unsigned frame=0;frame<60;++frame){step_car_forces(cars,controls);car_update_local_velocities(cars.data(),2);}
    check(cars[0].phys.fwd_speed>start,"Real initialized car accelerates");
    auto accelerated=cars[0].phys.fwd_speed;
    cars[0].phys.throttle=0;cars[0].phys.f14=4096;
    // Per-axle brake levels consumed by the original drivetrain.
    auto* raw=reinterpret_cast<unsigned char*>(&cars[0].phys);
    *reinterpret_cast<short*>(raw+0x16)=4096;*reinterpret_cast<short*>(raw+0x18)=4096;
    for(unsigned frame=0;frame<30;++frame){step_car_forces(cars,controls);car_update_local_velocities(cars.data(),2);}
    check(cars[0].phys.fwd_speed<accelerated,"Real initialized car brakes");
    CarSlot stationary{};place_race_car(stationary,course,asset.model,spec.specification,5,0,0);
    auto stopped=step_car_forces(std::span(&stationary,1),std::span(controls).first(1),true);
    check(stopped[0][0]==0 && stopped[0][1]==0,"Countdown preserves standing start");
    initialize(isolated);isolated.phys.steer_angle=256;
    for(unsigned frame=0;frame<30;++frame){step_car_forces(std::span(&isolated,1),std::span(controls).first(1));car_update_local_velocities(&isolated,1);}
    check(isolated.phys.yaw_vel!=0 && isolated.phys.side_speed!=0,"Real tire steering produces yaw and lateral motion");
    initialize(isolated);auto& reverse=isolated.phys;reverse.gear=0;
    reverse.fwd_speed=reverse.axle_fwd_speed[0]=reverse.axle_fwd_speed[1]=-50000;
    for(auto& velocity:reverse.vel)velocity=-velocity;
    reverse.engine_speed=int(std::int64_t(reverse.cfg.gear_ratio[0])*50000/4096);reverse.rpm=short(reverse.engine_speed*60/4096);
    PhysicsControls reverse_controls{1,1,0,0};
    for(unsigned frame=0;frame<30;++frame){step_car_forces(std::span(&isolated,1),std::span(&reverse_controls,1));car_update_local_velocities(&isolated,1);}
    check(reverse.fwd_speed<-50000 && reverse.gear==0,"Real initialized reverse acceleration");
    std::cout<<"PASS: original complete force sequence, independent cars, acceleration "<<start<<" -> "<<accelerated<<", braking -> "<<cars[0].phys.fwd_speed<<", countdown and movement deltas.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
