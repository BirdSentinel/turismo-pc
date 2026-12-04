#include "controller_profiles.hpp"
#include "replay_controls.hpp"
#include "save_game.hpp"
#include "race.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard event");}
int main(int argc,char** argv){try{
    ControllerProfiles profiles;turismo::PadState pad;pad.buttons=Cross|R2|L1;
    auto mapped=profiles.map(0,pad);check((mapped.buttons&(4|32|256))==(4|32|256),"Original accelerator/shift/rear-view bindings");
    check(profiles.edit(0,false,3,13),"Remap accelerator");
    check((profiles.map(0,pad).buttons&4)==0 && (profiles.map(0,pad).buttons&128)!=0,"Binding swap releases old accelerator");
    check((profiles.map(1,pad).buttons&4)!=0,"P1 edit leaked to P2");
    pad.buttons=Circle;check(profiles.map(0,pad).buttons&4,"New accelerator not applied");
    profiles.edit(0,false,10,15);pad.buttons=Square;auto camera=ControllerProfiles::camera_pad(pad,profiles.map(0,pad));
    check(camera.buttons&R2,"Remapped camera button ignored");
    for(unsigned value=0;value<256;++value){pad={};pad.analog_steering=true;pad.left_x=value;
        int delta=int(value)-128;int magnitude=std::clamp(std::abs(delta)-37,0,83);
        check(profiles.map(0,pad).steer==(delta<0?-1:1)*magnitude*64/83,"Original analog steering calibration");}
    profiles.edit(1,true,2,-2);pad={};pad.analog_steering=true;pad.left_x=0;pad.right_x=255;
    check(profiles.map(1,pad).steer==64 && profiles.map(0,pad).steer==-64,"Separate right-stick steering profile");
    profiles.edit(1,true,3,-2);pad.right_y=8;auto low=profiles.map(1,pad);pad.right_y=247;auto high=profiles.map(1,pad);
    check((low.analog&6)==6 && low.throttle==15 && low.brake==0 && high.throttle==0 && high.brake==15,"Original analog pedal mapping");
    Bytes state(46048,0xa5);profiles.commit(state);auto packed=pack_game_save(state);Bytes loaded(46048);unpack_game_save(loaded,packed);ControllerProfiles restored(loaded);
    for(unsigned p=0;p<2;++p)check(std::equal(profiles.profile(p).begin(),profiles.profile(p).end(),restored.profile(p).begin()),"Controller save roundtrip");
    for(unsigned i=0;i<state.size();++i)if(i<ControllerProfiles::state_offset || i>=ControllerProfiles::state_offset+82)check(state[i]==0xa5,"Profile commit damaged unrelated save bytes");
    auto invalid=state;invalid[ControllerProfiles::state_offset+26+3]=17;invalid[ControllerProfiles::state_offset+39]=0;
    bool rejected=false;try{ControllerProfiles(invalid).edit(0,true,3,-1);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid analog preset could index outside original table");
    check(argc==2,"Need data");
    // This compares two injected keyboard recordings; real hardware must not
    // contribute steering or pedals to either run.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);auto request=resolve_race(system,{});
    RaceOptions options;options.fast=true;options.max_frames=310;options.opponent_seed=17;options.controllers=ControllerProfiles{};
    RaceReplay first,second;CarSlot first_car{},second_car{};
    options.before_frame=[](unsigned f){if(f==1)key(SDL_SCANCODE_X,true);};
    options.recorded=[&](RaceReplay value){first=std::move(value);};options.observe=[&](unsigned,const CarSlot& car,const Image&){first_car=car;};
    run_race(platform,argv[1],request,options);key(SDL_SCANCODE_X,false);platform.poll();
    options.controllers->edit(0,false,3,13);options.before_frame=[](unsigned f){if(f==1)key(SDL_SCANCODE_C,true);};
    options.recorded=[&](RaceReplay value){second=std::move(value);};options.observe=[&](unsigned,const CarSlot& car,const Image&){second_car=car;};
    run_race(platform,argv[1],request,options);key(SDL_SCANCODE_C,false);platform.poll();
    check(first.input==second.input,"Rebinding changed recorded driving commands");
    check(std::memcmp(&first_car.phys,&second_car.phys,sizeof(first_car.phys))==0,"Rebound physical key changed race physics");
    std::cout<<"PASS: original controller defaults, independent profiles, binding swaps, calibrated axes/pedals, save roundtrip and remapped live race/replay equivalence\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
