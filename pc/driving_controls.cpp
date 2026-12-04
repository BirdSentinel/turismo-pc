#include "driving_controls.hpp"
#include "replay_controls.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
extern PhysScratch native_drivetrain_scratch;
extern volatile int frame_rate;
extern const unsigned char native_player_control_defaults[22];
extern short g_gtmain_throttle_rise_rate[2],g_gtmain_throttle_fall_rate[2];
extern short g_gtmain_brake_rise_rate[2],g_gtmain_brake_fall_rate[2];
extern short g_gtmain_handbrake_rise_rate[2],g_gtmain_handbrake_fall_rate[2];
void car_update_player_controls(void*,int,int);
void car_set_pedal_levels(int,int);
}
namespace turismo {
static_assert(sizeof(DrivingInput)==12 && offsetof(DrivingInput,shift)==8);
DrivingInput driving_input(const PadState& pad){
    return decode_replay_pad(replay_pad(pad));
}
PhysicsControls apply_driving_input(CarPhys& car,DrivingInput input,unsigned player){
    if(player>=2 || frame_rate<2 || car.dt<=0 || input.steer<-4096 || input.steer>4096 || input.brake<0 || input.brake>4096 || input.throttle<0 || input.throttle>4096 || input.shift<-1 || input.shift>1)
        throw std::invalid_argument("Invalid driving input");
    short* rates[]={g_gtmain_throttle_rise_rate,g_gtmain_throttle_fall_rate,g_gtmain_brake_rise_rate,g_gtmain_brake_fall_rate,g_gtmain_handbrake_rise_rate,g_gtmain_handbrake_fall_rate};
    for(unsigned j=0;j<6;++j)rates[j][player]=short(std::min(4096,409600/(native_player_control_defaults[player*11+j]*frame_rate)));
    native_drivetrain_scratch.step_time=car.dt;
    std::memset(&native_drivetrain_scratch.ctrl[player],0,4);
    car_update_player_controls(&car,reinterpret_cast<int>(&input),player);
    car_set_pedal_levels(reinterpret_cast<int>(&car),reinterpret_cast<int>(&input));
    PhysicsControls output{};std::memcpy(output.data(),&native_drivetrain_scratch.ctrl[player],4);return output;
}
}
