#include "battle_runner.hpp"
#include "battle_replay_file.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard input");}
using Snapshot=std::vector<int>;
Snapshot snapshot(const BattleRace& race){Snapshot out;for(const auto& slot:race.cars()){const auto& c=slot.phys;
    out.insert(out.end(),std::begin(c.pos),std::end(c.pos));out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));
    out.insert(out.end(),std::begin(c.axis_y),std::end(c.axis_y));
    out.insert(out.end(),{c.fwd_speed,c.rpm,c.gear,c.lap,c.rank,c.course_sector,c.course_dist,int(slot.car_index),c.mass});
    for(const auto& wheel:c.w)out.insert(out.end(),{wheel.temperature,wheel.grip,wheel.temperature_index});}
    out.push_back(race.timing().elapsed_ms());return out;
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;
    std::array<SDL_JoystickID,2> ids;std::array<SDL_Joystick*,2> sticks;
    for(unsigned i=0;i<2;++i){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;
        desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name=i?"Replay second":"Replay first";
        ids[i]=SDL_AttachVirtualJoystick(&desc);check(ids[i]!=0,"Attach controller");sticks[i]=SDL_OpenJoystick(ids[i]);check(sticks[i]!=nullptr,"Open controller");}
    auto button=[&](unsigned p,SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(sticks[p],b,down),"Set controller");SDL_UpdateJoysticks();};
    auto steer=[&](int value){check(SDL_SetJoystickVirtualAxis(sticks[1],SDL_GAMEPAD_AXIS_LEFTX,value),"Set analog steering");SDL_UpdateJoysticks();};
    platform.poll();std::array<ArcadeRaceSelection,2> selections;for(auto& p:selections)p.mode=2;
    selections[1].maker=1;selections[1].gear=1;selections[1].handling=1;
    BattleOptions options;options.fast=true;options.max_frames=360;
    options.handicap=2;options.tire_damage=1;
    options.controllers=ControllerProfiles{};options.controllers->edit(0,true,2,-1);
    options.controllers->edit(1,true,3,13);options.controllers->edit(1,true,7,11);
    std::optional<BattleReplay> saved;std::vector<Snapshot> expected;
    options.recorded=[&](BattleReplay replay){check(!saved,"Multiple recordings");saved=std::move(replay);};
    options.before_frame=[&](unsigned f){
        if(f==1){key(SDL_SCANCODE_X,true);button(1,SDL_GAMEPAD_BUTTON_EAST,true);}
        if(f==270)steer(20000);if(f==282)steer(-18000);if(f==294)steer(0);
        if(f==278 || f==279)button(1,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,f==278);
        if(f==295 || f==306)key(SDL_SCANCODE_LEFT,f==295);
        if(f==310 || f==311)button(1,SDL_GAMEPAD_BUTTON_START,f==310);
        if(f==320 || f==321)key(SDL_SCANCODE_RETURN,f==320);
        if(f==330){key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_Z,true);}
        if(f==345){button(1,SDL_GAMEPAD_BUTTON_EAST,false);button(1,SDL_GAMEPAD_BUTTON_WEST,true);}
    };
    options.observe=[&](unsigned f,const BattleRace& race,const Image&,bool){if(f<310 || f>320)expected.push_back(snapshot(race));};
    check(run_battle_race(platform,argv[1],selections,options)==RaceAction::FrameLimit && saved.has_value(),"Two-player recording");
    key(SDL_SCANCODE_Z,false);button(1,SDL_GAMEPAD_BUTTON_WEST,false);platform.poll();
    check(ReplayInput(saved->inputs[0]).frames()==expected.size()+1 && ReplayInput(saved->inputs[1]).frames()==expected.size()+1,"Pause frames or terminal marker incorrect");
    std::filesystem::create_directories(argv[2]);SystemData system(argv[1]);auto path=std::filesystem::path(argv[2])/"physics-roundtrip.gtb";
    write_battle_replay_file(path,*saved,system);saved=read_battle_replay_file(path,system);
    check(saved->handicap==2 && saved->tire_damage==1,"Recording lost live Battle options");
    unsigned played=0;BattleOptions playback;playback.fast=true;playback.max_frames=400;playback.replay=&*saved;
    playback.controllers=ControllerProfiles{};
    playback.recorded=[](BattleReplay){throw std::runtime_error("Playback replaced recording");};
    playback.completed=[](const std::array<CarSlot,2>&){throw std::runtime_error("Playback generated race result");};
    // Live controls deliberately oppose both recorded drivers.
    playback.before_frame=[&](unsigned f){
        if(f==1){key(SDL_SCANCODE_RIGHT,true);button(1,SDL_GAMEPAD_BUTTON_NORTH,true);}
        if(f==3 || f==7 || f==11)button(1,SDL_GAMEPAD_BUTTON_NORTH,false);
        if(f==6 || f==10)button(1,SDL_GAMEPAD_BUTTON_NORTH,true);
        if(f==4 || f==8 || f==12)key(SDL_SCANCODE_X,true);
        if(f==5 || f==9 || f==13)key(SDL_SCANCODE_X,false);
    };
    std::filesystem::create_directories(argv[2]);
    playback.observe=[&](unsigned f,const BattleRace& race,const Image&,bool paused){
        check(!paused && played<expected.size(),"Unexpected replay frame");
        check(race.replay_car_view(0)==(f>=4 && f<8),"P1 replay camera state or held-button repeat");
        check(race.replay_car_view(1)==(f<6),"P2 replay camera state or independent controls");
        check(race.show_hud(0)==!(f>=8 && f<12),"P1 replay HUD cycle");
        check(race.show_hud(1)==!(f>=6 && f<10),"P2 replay HUD cycle");
        for(unsigned p=0;p<2;++p)if(race.replay_car_view(p)){
            check(race.in_car(p) && !race.camera(p).introduction(),"Replay driver camera retained countdown introduction");
            DriverCamera expected_camera(0,214,false);const auto& pose=race.poses()[p];
            expected_camera.update(pose.position,pose.angles,race.cars()[p].phys.f28,0,0,30,false,false);
            check(race.view(p).position==expected_camera.view().position,"Replay driver camera follows wrong car");
        }
        if(snapshot(race)!=expected[played])throw std::runtime_error("Battle replay diverged at frame "+std::to_string(f));++played;
        if(f==4 || f==8 || f==12 || f==280 || f==349)platform.save_frame(std::filesystem::path(argv[2])/("battle-replay-"+std::to_string(f)+".bmp"));};
    check(run_battle_race(platform,argv[1],selections,playback)==RaceAction::Back && played==expected.size(),"Two-player replay end");
    check(platform.queued_audio_frames()==0,"Replay audio cleanup");
    auto invalid=selections;invalid[1].gear=0;bool rejected=false;try{run_battle_race(platform,argv[1],invalid,playback);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"Wrong P2 settings accepted");
    playback.observe={};playback.before_frame=[&](unsigned f){if(f==2)button(1,SDL_GAMEPAD_BUTTON_START,true);};
    check(run_battle_race(platform,argv[1],selections,playback)==RaceAction::Back,"P2 Start exits replay");
    for(unsigned i=0;i<2;++i){SDL_CloseJoystick(sticks[i]);SDL_DetachVirtualJoystick(ids[i]);}
    std::cout<<"PASS: "<<played<<" dual-stream replay frames match both drivers' physics, gears, track progress and clock; pause excluded, live controls ignored, P2 exit\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
