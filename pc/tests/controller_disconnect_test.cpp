#include "battle_runner.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard input");}
struct Controller {
    SDL_JoystickID id=0;SDL_Joystick* stick=nullptr;
    void attach(){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
        desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Disconnect test";
        id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");stick=SDL_OpenJoystick(id);check(stick!=nullptr,"Open controller");}
    void detach(){SDL_CloseJoystick(stick);stick=nullptr;check(SDL_DetachVirtualJoystick(id),"Detach controller");id=0;}
    ~Controller(){if(stick)SDL_CloseJoystick(stick);if(id)SDL_DetachVirtualJoystick(id);}
};
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;Controller controller;controller.attach();platform.poll();
    check(platform.gamepad_id()==controller.id,"Assigned controller identity");
    SystemData system(argv[1]);auto request=resolve_race(system,{});RaceOptions single;single.fast=true;single.max_frames=285;
    CarSlot frozen{};RaceReplay recording;single.recorded=[&](RaceReplay value){recording=std::move(value);};
    single.before_frame=[&](unsigned f){if(f==1){SDL_SetJoystickVirtualButton(controller.stick,SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();}if(f==270)controller.detach();if(f==274)controller.attach();
        if(f==278 || f==279)key(SDL_SCANCODE_RETURN,f==278);};
    single.observe=[&](unsigned f,const CarSlot& car,const Image&){if(f==269){check(car.phys.fwd_speed!=0,"Single-player car never started moving");frozen=car;}
        if(f>=270 && f<=278)check(std::memcmp(&car.phys,&frozen.phys,sizeof(car.phys))==0,"Disconnect/reconnect advanced single-player physics");};
    check(run_race(platform,argv[1],request,single)==RaceAction::FrameLimit,"Single-player disconnect run");
    check(ReplayInput(recording.input).frames()==277,"Disconnect pause frames entered single-player recording");
    // Disconnecting during playback must not pause a recorded race.
    RaceOptions playback;playback.fast=true;playback.max_frames=300;playback.replay=&recording;unsigned frames=0;
    playback.before_frame=[&](unsigned f){if(f==3)controller.detach();};
    playback.observe=[&](unsigned,const CarSlot&,const Image&){++frames;};
    check(run_race(platform,argv[1],request,playback)==RaceAction::Back && frames==276,"Disconnected replay did not finish");
    controller.attach();platform.poll();std::array<ArcadeRaceSelection,2> selections;for(auto& selection:selections)selection.mode=2;
    BattleOptions battle;battle.fast=true;battle.max_frames=285;BattleReplay saved;unsigned frozen_time=0;
    battle.recorded=[&](BattleReplay value){saved=std::move(value);};
    battle.before_frame=[&](unsigned f){if(f==1)check(!platform.gamepad_id(0) && platform.gamepad_id(1)==controller.id,"Battle controller assignment");
        if(f==270){auto old=controller.id;controller.detach();controller.attach();check(controller.id!=old,"Replacement has stale identity");}
        if(f==278 || f==279)key(SDL_SCANCODE_RETURN,f==278);};
    battle.observe=[&](unsigned f,const BattleRace& race,const Image&,bool paused){if(f==269){frozen_time=race.timing().elapsed_ms();check(frozen_time>0,"Battle never reached running clock");}
        if(f>=270 && f<=278)check(paused==(f<278) && race.timing().elapsed_ms()==frozen_time,"Controller replacement did not freeze battle");};
    check(run_battle_race(platform,argv[1],selections,battle)==RaceAction::FrameLimit,"Battle disconnect run");
    for(auto& stream:saved.inputs)check(ReplayInput(stream).frames()==277,"Disconnect pause frames entered battle replay");
    check(platform.gamepad_id()==controller.id && platform.queued_audio_frames()==0,"Assignment/audio cleanup");
    std::cout<<"PASS: unplug and same-frame replacement pause live races, reconnect requires explicit resume, paused frames excluded from both replay formats, playback unaffected\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
