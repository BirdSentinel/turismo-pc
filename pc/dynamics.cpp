#include "dynamics.hpp"
#include "physics_compat/gt_phys_math.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
extern PhysScratch native_drivetrain_scratch;
int native_step_deltas[6][4]{};
int g_gtmain_tire_hot_grip_loss_q12=0,g_gtmain_tire_pit_grip_thresh_q12=4096;
int g_gtmain_tire_temp_warn_thresh=0,g_gtmain_tire_warn_grip_loss_q12=0;
void step_car_dynamics(void*,int);
void update_car_wheel_loads(CarSlot*,int);
void update_car_slip_angles(void*,int);
void car_cache_step_deltas(CarSlot*,int);
void car_update_time_step(void*);
int curve_eval_i32(void*,int);
}
namespace turismo {
void prepare_car_forces(std::span<CarSlot> cars,bool countdown){
    if(cars.size()>6)throw std::invalid_argument("Invalid dynamics car count");
    for(auto& slot:cars){auto& car=slot.phys;
        if(car.gear>=8 || !car.cfg.gear_count || car.cfg.gear_count>7 || !car.cfg.mass || car.mass<=0)
            throw std::invalid_argument("Uninitialized dynamics car");
        for(auto& wheel:car.w)if(wheel.surface>=8)throw std::invalid_argument("Invalid dynamics surface");
        car.flag_698=countdown;
        if(car.timer_22)--car.timer_22;if(car.timer_0c)--car.timer_0c;
        if(car.timer_7ad && car.timer_7ad!=255)--car.timer_7ad;
        car_update_time_step(&car);
        if(car.slipstream_in)car.slipstream=static_cast<short>(std::min(4096,car.slipstream+car.slipstream_in*(car.dt/16)/4096));
        else car.slipstream=static_cast<short>(std::max(0,car.slipstream-car.dt/64));
        int slipstream=FMUL32(3072,4096-car.slipstream)+1024;
        int speed=std::abs(car.fwd_speed)>>5;int square=FMUL32(speed,speed);square=FMUL32(slipstream,square);
        car.drag_force=static_cast<short>(FMUL32(square,car.cfg.drag_k));if(car.fwd_speed>=0)car.drag_force=-car.drag_force;
        car.downforce_f=FMUL32(square,car.cfg.downforce_k_f);car.downforce_r=FMUL32(square,car.cfg.downforce_k_r);
        car.f690=curve_eval_i32(&car.cfg.torque_curve,car.engine_speed);
        int brake_slope;std::memcpy(&brake_slope,reinterpret_cast<unsigned char*>(&car.cfg)+0x104,4);
        car.f694=FMUL(brake_slope,car.engine_speed);
    }
    update_car_wheel_loads(cars.data(),static_cast<int>(cars.size()));update_car_slip_angles(cars.data(),static_cast<int>(cars.size()));
}
std::vector<PhysicsDelta> integrate_car_forces(std::span<CarSlot> cars,std::span<const PhysicsControls> controls){
    if(cars.size()>6 || cars.size()!=controls.size())throw std::invalid_argument("Invalid dynamics car count");
    for(unsigned i=0;i<cars.size();++i)std::memcpy(&native_drivetrain_scratch.ctrl[i],controls[i].data(),4);
    step_car_dynamics(cars.data(),static_cast<int>(cars.size()));
    car_cache_step_deltas(cars.data(),static_cast<int>(cars.size()));
    std::vector<PhysicsDelta> out(cars.size());
    for(unsigned i=0;i<out.size();++i)std::copy_n(native_step_deltas[i],4,out[i].begin());
    return out;
}
std::vector<PhysicsDelta> step_car_forces(std::span<CarSlot> cars,std::span<const PhysicsControls> controls,bool countdown){
    if(cars.size()!=controls.size())throw std::invalid_argument("Invalid dynamics control count");
    prepare_car_forces(cars,countdown);return integrate_car_forces(cars,controls);
}
}
