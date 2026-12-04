#include "negcon_screen.hpp"
#include "race.hpp"
#include "replay_controls.hpp"
#include "options_screen.hpp"
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output directory");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;std::filesystem::create_directories(argv[2]);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_WHEEL;desc.naxes=4;desc.nbuttons=16;desc.nhats=1;desc.vendor_id=0x1234;desc.product_id=0x9876;desc.name="Native neGcon test adapter";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id,"Attach raw adapter");auto stick=SDL_OpenJoystick(id);check(stick,"Open raw adapter");platform.poll();
    char guid[33];SDL_GUIDToString(SDL_GetJoystickGUID(stick),guid,sizeof(guid));
    auto path=std::filesystem::path(argv[2])/"controllers.cfg";
    {std::ofstream file(path);file<<"# SDL raw adapter test\ndevice 1 "<<guid<<" 0\naxis 1 twist 0 -32768 32767\naxis 1 i 1 32767 -32768\naxis 1 ii 2 0 32767\naxis 1 l 3 -32768 32767\nhat 1 0\n";
        const char* names[]={"select","l3","r3","start","up","right","down","left","l2","r2","l1","r1","triangle","circle","cross","square"};
        for(unsigned i=0;i<16;++i)file<<"button 1 "<<names[i]<<" "<<i<<"\n";
    }
    auto configs=read_negcon_adapters(path);platform.configure_negcon(configs);ControllerProfiles profiles;
    auto axes=[&](unsigned twist,unsigned accel,unsigned brake,unsigned l=0){
        SDL_SetJoystickVirtualAxis(stick,0,Sint16(int(twist)*257-32768));SDL_SetJoystickVirtualAxis(stick,1,Sint16(32767-int(accel)*257));
        SDL_SetJoystickVirtualAxis(stick,2,Sint16((brake*32767+127)/255));SDL_SetJoystickVirtualAxis(stick,3,Sint16(int(l)*257-32768));SDL_UpdateJoysticks();
    };
    for(unsigned value=0;value<256;++value){axes(value,value,value,value);platform.poll();auto pad=platform.pad();
        check(pad.negcon_axes && *pad.negcon_axes==std::array<std::uint8_t,4>{std::uint8_t(value),std::uint8_t(value),std::uint8_t(value),std::uint8_t(value)},"Raw/reversed/unipolar axis conversion or unwanted dead zone");
        check(pad.buttons==(value>=104?(Cross|Square|L1):0),"Original analog menu-button threshold");
        auto actual=profiles.map(0,pad),expected=profiles.map_negcon(0,pad.buttons,*pad.negcon_axes);
        check(actual.analog==7 && actual.steer==expected.steer && actual.throttle==expected.throttle && actual.brake==expected.brake,"Adapter did not route through original neGcon controls");
        auto fallback=replay_pad(pad);check(fallback.steer==actual.steer && fallback.throttle==actual.throttle && fallback.brake==actual.brake,"Default race input lost neGcon axes");
    }
    axes(128,0,0);
    for(unsigned bit=0;bit<16;++bit){SDL_SetJoystickVirtualButton(stick,bit,true);SDL_UpdateJoysticks();platform.poll();check(platform.pad().buttons==(1u<<bit),"Raw button mapping");SDL_SetJoystickVirtualButton(stick,bit,false);}
    SDL_SetJoystickVirtualHat(stick,0,SDL_HAT_RIGHTUP);SDL_UpdateJoysticks();platform.poll();check(platform.pad().buttons==(Up|Right),"Adapter D-pad hat");SDL_SetJoystickVirtualHat(stick,0,SDL_HAT_CENTERED);
    // The real screen consumes raw adapter axes and buttons without an injected channel source.
    axes(40,0,0);platform.poll();NegconScreenOptions screen;screen.fast=true;screen.max_frames=15;
    screen.axes=[&](unsigned player){return platform.negcon_axes(player);};
    screen.before_frame=[&](unsigned frame){
        axes(frame<4?40:210,0,0);
        SDL_SetJoystickVirtualButton(stick,11,frame==2 || frame==4);
        SDL_SetJoystickVirtualButton(stick,5,frame==6);SDL_SetJoystickVirtualButton(stick,4,frame==8);SDL_SetJoystickVirtualButton(stick,14,frame==10);SDL_UpdateJoysticks();
    };
    check(run_negcon_screen(platform,argv[1],profiles,0,screen)==NegconScreenAction::Back && profiles.profile(0)[19]==129,"SDL adapter calibration capture/edit/exit");
    SDL_SetJoystickVirtualButton(stick,14,false);axes(129,0,0);platform.poll();
    Bytes state(46048);profiles.commit(state);GameOptions settings(state);OptionsScreenOptions menu;menu.fast=true;menu.max_frames=25;
    menu.calibration=screen;menu.calibration.axes={};unsigned calibration_frames=0;
    menu.calibration.observe=[&](unsigned,const NegconCalibration&,const Image&){++calibration_frames;};
    SDL_Scancode last=SDL_SCANCODE_UNKNOWN;
    auto key=[](SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;SDL_PushEvent(&event);};
    menu.before_frame=[&](unsigned frame){
        if(last!=SDL_SCANCODE_UNKNOWN)key(last,false);last=SDL_SCANCODE_UNKNOWN;
        if(frame==2 || frame==4)last=SDL_SCANCODE_RIGHT;
        if(frame==6 || frame==14)last=SDL_SCANCODE_X;
        if(frame==8 || frame==10)last=SDL_SCANCODE_LEFT;
        if(frame==12)last=SDL_SCANCODE_UP;
        if(frame==16 || frame==18)last=SDL_SCANCODE_V;
        if(frame==15)SDL_SetJoystickVirtualButton(stick,14,false);
        if(last!=SDL_SCANCODE_UNKNOWN)key(last,true);
    };
    auto capture=screen.before_frame;menu.calibration.before_frame=[&](unsigned frame){if(frame==1)key(SDL_SCANCODE_X,false);capture(frame);};
    check(run_options_screen(platform,argv[1],settings,menu)==OptionsAction::Back && calibration_frames==9 && settings.controllers.profile(0)[19]==130,"Options did not use configured SDL adapter channels");
    key(SDL_SCANCODE_V,false);platform.poll();profiles=settings.controllers;
    // A normal gamepad remains available to the other Battle player.
    SDL_VirtualJoystickDesc gp{};gp.version=sizeof(gp);gp.type=SDL_JOYSTICK_TYPE_GAMEPAD;gp.naxes=SDL_GAMEPAD_AXIS_COUNT;gp.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;gp.axis_mask=(1u<<gp.naxes)-1;gp.button_mask=(1u<<gp.nbuttons)-1;gp.name="Other Battle controller";
    auto gp_id=SDL_AttachVirtualJoystick(&gp);auto gamepad=SDL_OpenJoystick(gp_id);check(gamepad,"Other gamepad");SDL_SetJoystickVirtualButton(gamepad,SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();platform.poll();
    {BattleInputScope battle(platform);check(platform.pad(0).negcon_axes && !platform.pad(1).negcon_axes && (platform.pad(1).buttons&Cross),"P1 adapter/P2 gamepad routing");}
    auto swapped=configs;swapped[1]=swapped[0];swapped[0].reset();platform.configure_negcon(swapped);
    {BattleInputScope battle(platform);check(platform.pad(1).negcon_axes && !platform.pad(0).negcon_axes && (platform.pad(0).buttons&Cross),"P2 adapter/P1 gamepad routing");}
    platform.configure_negcon(configs);SDL_CloseJoystick(gamepad);SDL_DetachVirtualJoystick(gp_id);platform.poll();
    SystemData system(argv[1]);auto request=resolve_race(system,{});RaceOptions race;race.fast=true;race.max_frames=310;race.opponent_seed=17;race.controllers=profiles;
    RaceReplay recorded;std::vector<decltype(CarSlot{}.phys)> physics;
    race.before_frame=[&](unsigned frame){axes(frame<285?129:148,240,0);};
    race.recorded=[&](RaceReplay value){recorded=std::move(value);};
    race.observe=[&](unsigned,const CarSlot& car,const Image&){physics.push_back(car.phys);};
    check(run_race(platform,argv[1],request,race)==RaceAction::FrameLimit && !recorded.input.empty(),"Live adapter race recording");
    check(physics.front().pos[0]!=physics.back().pos[0] || physics.front().pos[2]!=physics.back().pos[2],"Analog accelerator did not drive car");
    race.before_frame={};race.recorded={};race.replay=&recorded;unsigned compared=0;
    race.observe=[&](unsigned,const CarSlot& car,const Image&){check(compared<physics.size() && std::memcmp(&car.phys,&physics[compared],sizeof(car.phys))==0,"Adapter replay differs from live physics");++compared;};
    check(run_race(platform,argv[1],request,race)==RaceAction::FrameLimit && compared==physics.size(),"Full recorded adapter replay");
    race.replay=nullptr;decltype(CarSlot{}.phys) frozen{};unsigned paused_frames=0;
    race.before_frame=[&](unsigned frame){
        if(frame==300){SDL_CloseJoystick(stick);stick=nullptr;SDL_DetachVirtualJoystick(id);id=0;}
        else if(stick)axes(129,240,0);
    };
    race.observe=[&](unsigned frame,const CarSlot& car,const Image&){if(frame==299)frozen=car.phys;if(frame>=300){check(std::memcmp(&car.phys,&frozen,sizeof(frozen))==0,"Adapter unplug did not pause live race");++paused_frames;}};
    check(run_race(platform,argv[1],request,race)==RaceAction::FrameLimit && paused_frames==11,"Adapter disconnect race");
    check(!platform.negcon_axes(0) && !platform.pad().negcon_axes && !platform.gamepad_id(0),"Disconnected adapter retained input/identity");
    id=SDL_AttachVirtualJoystick(&desc);stick=SDL_OpenJoystick(id);check(stick,"Reconnect adapter");axes(128,0,0);platform.poll();check(platform.negcon_axes(0).has_value(),"Adapter reconnect failed");
    auto invalid=configs;invalid[0]->axes[0].maximum=invalid[0]->axes[0].minimum;bool rejected=false;try{platform.configure_negcon(invalid);}catch(const std::invalid_argument&){rejected=true;}check(rejected && platform.negcon_axes(0),"Invalid configuration destroyed active adapter");
    invalid=configs;invalid[0]->axes[0].index=20;platform.configure_negcon(invalid);check(!platform.negcon_axes(0),"Out-of-device channel returned fabricated data");
    auto identical=SDL_AttachVirtualJoystick(&desc);check(identical,"Second identical adapter");platform.poll();
    auto two=configs;two[1]=two[0];two[1]->occurrence=1;platform.configure_negcon(two);
    check(platform.gamepad_id(0)==id && platform.gamepad_id(1)==identical,"Two identical adapter assignment");
    SDL_CloseJoystick(stick);stick=nullptr;SDL_DetachVirtualJoystick(id);id=0;platform.poll();
    check(!platform.gamepad_id(0) && platform.gamepad_id(1)==identical && !platform.negcon_axes(0),"Unplug stole other player's identical adapter");
    SDL_DetachVirtualJoystick(identical);platform.poll();
    platform.configure_negcon({});platform.poll();
    {std::ofstream file(path);file<<"device 1 "<<guid<<" 0\naxis 1 twist 0 0 0\n";}
    rejected=false;try{read_negcon_adapters(path);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Malformed configuration accepted");
    std::cout<<"PASS: configured raw SDL neGcon, all 256 axis values, buttons/hat, live calibration, mixed Battle slots, 310-frame live/replay physics, disconnect/reconnect and invalid configuration\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
