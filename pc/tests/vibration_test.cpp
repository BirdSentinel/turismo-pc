#include "race_vibration.hpp"
#include "race.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool v,const char* why){if(!v)throw std::runtime_error(why);}
struct Controller {
    SDL_JoystickID id=0;SDL_Joystick* stick=nullptr;unsigned low=0,high=0,calls=0;
    static bool SDLCALL rumble(void* user,Uint16 low,Uint16 high){auto& self=*static_cast<Controller*>(user);self.low=low;self.high=high;++self.calls;return true;}
    void attach(){SDL_VirtualJoystickDesc d{};d.version=sizeof(d);d.type=SDL_JOYSTICK_TYPE_GAMEPAD;d.naxes=SDL_GAMEPAD_AXIS_COUNT;d.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
        d.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;d.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;d.name="Turismo rumble test";d.userdata=this;d.Rumble=rumble;
        id=SDL_AttachVirtualJoystick(&d);check(id!=0,"Attach virtual pad");stick=SDL_OpenJoystick(id);check(stick,"Open virtual pad");}
    ~Controller(){if(stick)SDL_CloseJoystick(stick);if(id)SDL_DetachVirtualJoystick(id);}
};
void focus(Platform& p,bool active){SDL_Event event{};event.type=active?SDL_EVENT_WINDOW_FOCUS_GAINED:SDL_EVENT_WINDOW_FOCUS_LOST;SDL_PushEvent(&event);p.poll();}
void key(SDL_Scancode code,bool down){SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=code;e.key.down=down;SDL_PushEvent(&e);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;Controller a;a.attach();platform.poll();focus(platform,true);
    std::array<CarSlot,3> cars{};cars[0].driver=1;cars[0].phys.vibration_level=128;cars[0].phys.vibration_on=1;cars[1].driver=2;cars[1].phys.vibration_level=255;cars[2].driver=0;cars[2].phys.vibration_level=77;
    update_race_vibration(platform,cars,true,false,false,false);check(a.low==32896 && a.high==65535,"Original large/small motor mapping");
    for(unsigned reason=0;reason<4;++reason){update_race_vibration(platform,cars,true,false,false,false);
        update_race_vibration(platform,cars,reason!=0,reason==1,reason==2,reason==3);check(!a.low && !a.high,"Disabled/replay/finish/pause vibration survived");}
    {BattleInputScope battle(platform);update_race_vibration(platform,cars,true,false,false,false);check(a.low==65535 && !a.high,"Single Battle pad did not belong to P2");}
    check(!a.low && !a.high,"Input scope retained rumble");
    Controller b;b.attach();platform.poll();{BattleInputScope battle(platform);update_race_vibration(platform,cars,true,false,false,false);
        check(a.low==32896 && a.high==65535 && b.low==65535 && !b.high,"Two players shared rumble channels");}
    update_race_vibration(platform,cars,true,false,false,false);focus(platform,false);check(!a.low && !b.low,"Focus loss retained rumble");
    update_race_vibration(platform,cars,true,false,false,false);check(!a.low && !b.low,"Background frame restarted rumble");focus(platform,true);
    SystemData system(argv[1]);auto request=resolve_race(system,{});RaceOptions options;options.fast=true;options.max_frames=330;
    unsigned active=0,paused=0;std::optional<RaceReplay> recording;
    options.recorded=[&](RaceReplay r){recording=std::move(r);};
    options.before_frame=[&](unsigned f){if(f==1){SDL_SetJoystickVirtualButton(a.stick,SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();}
        if(f==300 || f==310)key(SDL_SCANCODE_RETURN,true);if(f==301 || f==311)key(SDL_SCANCODE_RETURN,false);};
    options.observe=[&](unsigned f,const CarSlot& car,const Image&){bool pause=f>=300 && f<310;
        check(a.low==(pause?0:unsigned(car.phys.vibration_level)*257) && a.high==(pause?0:car.phys.vibration_on?65535:0),"Live race rumble differs from original telemetry");
        check(!b.low && !b.high,"AI sent rumble to unused P2");if(a.low || a.high)++active;if(pause)++paused;};
    check(run_race(platform,argv[1],request,options)==RaceAction::FrameLimit && active && paused==10,"Live rumble/pause coverage");
    check(!a.low && !a.high && !b.low && !b.high,"Race exit retained vibration");
    RaceOptions playback;playback.fast=true;playback.max_frames=4;playback.replay=&*recording;
    playback.before_frame=[&](unsigned){update_race_vibration(platform,cars,true,false,false,false);};
    playback.observe=[&](unsigned,const CarSlot&,const Image&){check(!a.low && !a.high && !b.low && !b.high,"Replay failed to stop stale rumble");};
    run_race(platform,argv[1],request,playback);
    RaceOptions disabled;disabled.fast=true;disabled.max_frames=4;disabled.vibration=false;
    disabled.before_frame=playback.before_frame;disabled.observe=playback.observe;
    check(run_race(platform,argv[1],request,disabled)==RaceAction::FrameLimit,"Disabled vibration race failed");
    struct Interrupted {};
    RaceOptions interrupted;interrupted.fast=true;interrupted.max_frames=4;
    interrupted.before_frame=[&](unsigned){update_race_vibration(platform,cars,true,false,false,false);
        check(a.low && b.low,"Exception fixture did not start motors");throw Interrupted{};};
    bool caught=false;try{run_race(platform,argv[1],request,interrupted);}catch(const Interrupted&){caught=true;}
    check(caught && !a.low && !a.high && !b.low && !b.high,"Exception exit retained vibration");
    std::cout<<"PASS: SDL virtual motor callbacks, independent ports, policy gates, focus, live telemetry, pause, replay, disabled option and normal/exception exit; "<<active<<" vibrating live frames\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
