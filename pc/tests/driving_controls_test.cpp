#include "driving_controls.hpp"
#include "race_car_setup.hpp"
#include "ai_controls.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" void car_update_local_velocities(CarSlot*,int);
extern "C" void car_set_pedal_levels(int,int);
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");const std::filesystem::path data(argv[1]);
    SystemData system(data);CarDatabase db(data);ArcadeCars models(data);ArcadeRaceSelection selection{};
    auto req=resolve_race(system,selection);RaceCourseAssets course(data,req.course_id);auto asset=models.load(0,0);
    auto spec=load_race_car_specification(db,req);CarSlot slot{};
    place_race_car(slot,course,asset.model,spec.specification,5,0,0);
    Platform platform;SDL_Event event{};event.type=SDL_EVENT_KEY_DOWN;event.key.scancode=SDL_SCANCODE_X;event.key.down=true;
    check(SDL_PushEvent(&event),"Keyboard input injection");platform.poll();
    auto input=driving_input(platform.pad());check(input.throttle==1,"SDL keyboard throttle mapping");
    auto frame=[&](DrivingInput input,bool countdown=false){
        prepare_car_forces(std::span(&slot,1),countdown);
        auto controls=apply_driving_input(slot.phys,input);
        auto delta=integrate_car_forces(std::span(&slot,1),std::span(&controls,1));
        car_update_local_velocities(&slot,1);return delta[0];
    };
    for(unsigned i=0;i<60;++i)frame(input,true);
    check(slot.phys.fwd_speed==0 && slot.phys.rpm>slot.phys.cfg.idle_rpm,"Countdown permits revving without movement");
    for(unsigned i=0;i<180;++i)frame(input);
    check(slot.phys.fwd_speed>10000,"Original player clutch launches from rest");
    auto speed=slot.phys.fwd_speed;
    input.throttle=0;input.brake=1;
    for(unsigned i=0;i<60;++i)frame(input);
    check(slot.phys.fwd_speed<speed,"Original player brake slows car");
    place_race_car(slot,course,asset.model,spec.specification,5,1,0);
    PadState analog;analog.analog_steering=true;analog.left_x=0;
    auto analog_input=driving_input(analog);check(analog_input.flags==1 && analog_input.steer==4096,"Analog steering mapping");
    frame(analog_input);check(slot.phys.steer_angle>0,"Analog left steering");
    analog.left_x=128;frame(driving_input(analog));check(slot.phys.steer_angle==0,"Analog recentering remains analog");
    PadState digital;digital.buttons=Right;frame(driving_input(digital));check(slot.phys.steer_angle<0,"Digital right steering spring");
    digital.buttons=Circle|R1;auto mapped=driving_input(digital);auto output=apply_driving_input(slot.phys,mapped);
    check(output[2]==1 && slot.phys.f69c==4096,"Shift and handbrake mapping");
    for(auto& wheel:slot.phys.w)wheel.slip=4096;
    DrivingInput brake{};brake.brake=1;apply_driving_input(slot.phys,brake);
    auto* raw=reinterpret_cast<unsigned char*>(&slot.phys);
    check(*reinterpret_cast<short*>(raw+0x16)==0 && *reinterpret_cast<short*>(raw+0x18)==0,"Original ABS reduces locked-wheel braking");
    DrivingLines lines(course);lines.set_car_line(slot.phys,lines.pick(6));
    unsigned routes=0;
    for(unsigned player=0;player<2;++player)for(unsigned mode=0;mode<8;++mode)for(unsigned timer:{0u,1u,150u}){
        auto actual=slot.phys;actual.drive_mode=mode;actual.timer_0c=timer;actual.idx=player;auto expected=actual;
        DrivingInput controls{};controls.flags=7;controls.steer=2048;controls.throttle=2048;controls.brake=1024;
        auto output=apply_player_race_input(actual,controls,lines,player,0,1000,60);
        PhysicsControls reference;
        if(mode==DRIVE_RACE || timer)reference=apply_driving_input(expected,controls,player);
        else {reference=apply_ai_input(expected,lines,player,0,1000,60);car_set_pedal_levels(reinterpret_cast<int>(&expected),reinterpret_cast<int>(&controls));}
        check(output==reference && std::memcmp(&actual,&expected,sizeof(actual))==0,"Player pit/finish dispatch differs from original update_car_physics");
        check(*(reinterpret_cast<unsigned char*>(&actual)+0x7ae)==0x48,"Autopilot lost player pedal display");++routes;
    }
    std::cout<<"PASS: "<<routes<<" player/autopilot/service dispatch cases; SDL throttle, clutch, steering, brake and ABS\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
