#include "drivetrain.hpp"
#include "fixed_math.hpp"
#include <cstring>
#include <stdexcept>
extern "C" {
PhysScratch native_drivetrain_scratch{};
int car_engine_torque(void*);
void car_update_gearbox(CarPhys*,int);
void car_calc_drivetrain(void*,int);
void car_calc_longitudinal_forces(void*,int);
void car_store_wheel_slip(CarPhys*,int);
void car_integrate_axle_speed(CarPhys*,int,int);
void car_integrate_longitudinal(CarPhys*,int);
void car_integrate_world_velocity(void*);
void car_integrate_yaw_and_lateral(CarPhys*,int);
void car_calc_cornering_forces(void*);
void car_calc_lateral_forces(CarPhys*,int);
}
namespace turismo {
static_assert(sizeof(PhysScratch)==532);
static_assert(offsetof(PhysScratch,ctrl)==0x1fc);
int engine_torque(CarPhys& car){native_drivetrain_scratch.step_time=car.dt;return car_engine_torque(&car);}
DriveForces calculate_drive_forces(CarPhys& car,std::array<signed char,4> controls){
    if(car.gear>=8 || car.cfg.drivetrain>4 || !(car.cfg.mass&65535))throw std::invalid_argument("Invalid drivetrain parameters");
    native_drivetrain_scratch.step_time=car.dt;std::memcpy(&native_drivetrain_scratch.ctrl[0],controls.data(),4);
    car_calc_drivetrain(&car,0);auto& s=native_drivetrain_scratch.car[0];
    return {s.axle[0].f04,s.axle[1].f04,s.axle[0].f08,s.axle[1].f08,s.f38,s.f3c,s.f44};
}
void calculate_tire_forces(CarPhys& car,int reference_speed){
    native_drivetrain_scratch.car[0].f48=reference_speed;
    car_calc_longitudinal_forces(&car,0);car_store_wheel_slip(&car,0);
}
void calculate_lateral_forces(CarPhys& car){
    for(auto& wheel:car.w)if(wheel.surface>=8)throw std::invalid_argument("Invalid tire surface");
    auto& work=native_drivetrain_scratch.car[0];work.steer_sin=static_cast<short>(fixed_sin(car.steer_angle));work.steer_cos=static_cast<short>(fixed_cos(car.steer_angle));
    car_calc_cornering_forces(&car);car_calc_lateral_forces(&car,0);
}
void integrate_axle_speeds(CarPhys& car,int step_time){
    if(car.gear>=8 || !car.cfg.c444[car.gear])throw std::invalid_argument("Invalid axle gear ratio");
    for(unsigned i=0;i<2;++i)if((car.axle_flags[i]&6) && !car.cfg.c498[i])throw std::invalid_argument("Invalid axle inertia");
    native_drivetrain_scratch.step_time=step_time;
    for(unsigned i=0;i<2;++i)car_integrate_axle_speed(&car,0,i);
}
void integrate_body_velocity(CarPhys& car,int inverse_inertia,int rolling_drag){
    auto& work=native_drivetrain_scratch.car[0];native_drivetrain_scratch.step_time=car.dt;
    work.steer_sin=static_cast<short>(fixed_sin(car.steer_angle));work.steer_cos=static_cast<short>(fixed_cos(car.steer_angle));
    work.f44=inverse_inertia;work.f50=rolling_drag;
    car_integrate_longitudinal(&car,0);car_integrate_yaw_and_lateral(&car,0);car_integrate_world_velocity(&car);
}
void step_gearbox(CarPhys& car,std::array<signed char,4> controls,int previous_engine_speed,int geared_wheel_speed){
    if(car.gear>=8 || car.cfg.gear_count>7 || !car.cfg.gear_count)throw std::invalid_argument("Invalid gearbox parameters");
    if(car.gear>0 && car.gear<car.cfg.gear_count && !car.cfg.gear_ratio[car.gear])throw std::invalid_argument("Zero gear ratio");
    native_drivetrain_scratch.step_time=car.dt;native_drivetrain_scratch.car[0].f38=previous_engine_speed;native_drivetrain_scratch.car[0].f3c=geared_wheel_speed;
    std::memcpy(&native_drivetrain_scratch.ctrl[0],controls.data(),4);car_update_gearbox(&car,0);
}
}
