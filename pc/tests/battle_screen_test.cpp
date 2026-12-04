#include "battle_screen.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard input");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;std::array<SDL_JoystickID,2> ids;std::array<SDL_Joystick*,2> sticks;
    for(unsigned i=0;i<2;++i){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;
        desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name=i?"Battle player two":"Battle player one";
        ids[i]=SDL_AttachVirtualJoystick(&desc);check(ids[i]!=0,"Attach battle controller");sticks[i]=SDL_OpenJoystick(ids[i]);check(sticks[i]!=nullptr,"Open battle controller");}
    auto button=[&](unsigned player,SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(sticks[player],b,down),"Controller input");SDL_UpdateJoysticks();};
    key(SDL_SCANCODE_X,true);platform.poll();check(platform.gamepad_count()==2,"Two controllers not detected");
    BattleScreen screen(platform,argv[1]);BattleScreenOptions options;options.fast=true;options.max_frames=80;
    options.before_frame=[&](unsigned f){
        if(f==2 || f==6 || f==26 || f==46)key(SDL_SCANCODE_X,false);
        if(f==5 || f==25 || f==45 || f==65)key(SDL_SCANCODE_X,true);
        if(f==3 || f==4)button(1,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==3);
        if(f==7 || f==25 || f==45 || f==65)button(1,SDL_GAMEPAD_BUTTON_SOUTH,true);
        if(f==8 || f==26 || f==46)button(1,SDL_GAMEPAD_BUTTON_SOUTH,false);
        if(f==10 || f==11)button(1,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,f==10);
        if(f==60 || f==61)button(0,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,f==60);
    };
    unsigned frames=0;std::uint64_t energy=0;
    options.observe=[&](unsigned f,const BattleSelection& menu,const Image& image){frames=f;
        check(image.width==320 && image.height==240,"Two-player native resolution");
        if(f==1)check(menu.player(0).step==0,"Held entry confirm skipped manufacturer");
        if(f==6)check(menu.player(0).step==1 && menu.player(1).step==0,"Player one confirmed both players");};
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){check(pcm.size()==1470 || pcm.size()==1472,"Menu sound cadence");for(auto sample:pcm)energy+=std::abs(int(sample));};
    auto result=screen.run(options);check(result.action==BattleScreenAction::Ready && frames==65,"Interactive two-player ready transition");
    check(result.players[0].maker==0 && result.players[0].gear==1 && result.players[1].maker==1 && result.players[1].model==1 && result.players[1].gear==0,"Independent keyboard/controller selections");
    check(energy>0 && platform.queued_audio_frames()==0,"Two-player sound lifecycle");
    options.max_frames=20;options.observe_audio={};options.before_frame=[&](unsigned f){
        if(f==2){key(SDL_SCANCODE_X,false);button(1,SDL_GAMEPAD_BUTTON_SOUTH,false);}
        if(f==16)button(1,SDL_GAMEPAD_BUTTON_NORTH,true);};
    options.observe=[&](unsigned f,const BattleSelection& menu,const Image&){if(f==20)
        check(menu.player(0).step==24 && menu.player(1).step==2 && menu.player(1).selection.model==1,"Course-return state/independent cancellation");};
    check(screen.run(options).action==BattleScreenAction::FrameLimit,"Return to two-player selection");
    options.observe={};options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(screen.run(options).action==BattleScreenAction::Closed && platform.queued_audio_frames()==0,"Two-player window close");
    for(unsigned i=0;i<2;++i){SDL_CloseJoystick(sticks[i]);SDL_DetachVirtualJoystick(ids[i]);}
    std::cout<<"PASS: two-player SDL screen, keyboard and two gamepads, independent selections, held-confirm suppression, sound, course return and close\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
