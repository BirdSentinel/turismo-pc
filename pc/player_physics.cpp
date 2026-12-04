#include "player_physics.hpp"
#include "wall_collision.hpp"
#include "body_pose.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {extern volatile int frame_rate;extern int g_gtmain_phys_dt_fixed;}
namespace turismo {
void step_player_physics(const RaceCourseAssets& course,CarSlot& slot,const PadState& input,int rate,bool countdown){
    if(rate!=30 && rate!=60)throw std::invalid_argument("Unsupported race physics rate");
    frame_rate=rate;g_gtmain_phys_dt_fixed=65536/rate;
    auto cars=std::span(&slot,1);prepare_car_forces(cars,countdown);
    auto controls=apply_driving_input(slot.phys,driving_input(input));
    auto deltas=integrate_car_forces(cars,std::span(&controls,1));
    advance_course_collisions(course,cars,deltas,countdown);
    auto& car=slot.phys;
    if(!countdown && car.impact){car.impact=std::min<int>(car.impact,4096);if(car.timer_22<rate*3/5)car.timer_22=rate;}
    std::array<WheelContactSample,4> contacts;sample_wheel_contacts(course,cars,contacts);
    step_body_pose(cars,rate,countdown,0);
}
}
