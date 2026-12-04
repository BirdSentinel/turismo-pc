#include "ai_controls.hpp"
#include <cstring>
#include <stdexcept>
extern "C" {
extern PhysScratch native_drivetrain_scratch;
extern volatile int frame_rate;
int native_ai_clock_ticks=0;
short native_ai_countdown_frames=0,native_ai_lap_limit=2;
short g_gtmain_active_car_count=6;
void car_update_ai(CarPhys*,int,int);
void car_set_pedal_levels(int,int);
}
namespace turismo {
PhysicsControls apply_ai_input(CarPhys& car,const DrivingLines& lines,unsigned index,
    int countdown_frames,int clock_ticks,unsigned lap_limit){
    if(index>=6 || countdown_frames<0 || countdown_frames>32767 || clock_ticks<0 || lap_limit>100 ||
       frame_rate<2 || car.dt<=0 || !car.f6ac || !lines.size(car.line))
        throw std::invalid_argument("Uninitialized AI control state");
    DrivingLines::Scope scope(lines);
    native_ai_countdown_frames=static_cast<short>(countdown_frames);
    native_ai_clock_ticks=clock_ticks;native_ai_lap_limit=static_cast<short>(lap_limit);
    native_drivetrain_scratch.step_time=car.dt;
    std::memset(&native_drivetrain_scratch.ctrl[index],0,4);
    car_update_ai(&car,0,index);
    PhysicsControls controls{};std::memcpy(controls.data(),&native_drivetrain_scratch.ctrl[index],4);return controls;
}
PhysicsControls apply_player_race_input(CarPhys& car,DrivingInput input,const DrivingLines& lines,unsigned index,
    int countdown,int ticks,unsigned laps){
    if(index>=2)throw std::invalid_argument("Invalid player control slot");
    if(car.drive_mode==DRIVE_RACE || car.timer_0c)return apply_driving_input(car,input,index);
    auto controls=apply_ai_input(car,lines,index,countdown,ticks,laps);
    car_set_pedal_levels(reinterpret_cast<int>(&car),reinterpret_cast<int>(&input));
    return controls;
}
}
