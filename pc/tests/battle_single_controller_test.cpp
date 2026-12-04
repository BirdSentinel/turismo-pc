#include "battle_screen.hpp"
#include "battle_runner.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard input");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");Platform platform;
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;
    desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Keyboard partner";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");auto* stick=SDL_OpenJoystick(id);check(stick!=nullptr,"Open controller");
    auto button=[&](SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(stick,b,down),"Set controller");SDL_UpdateJoysticks();};
    platform.poll();button(SDL_GAMEPAD_BUTTON_WEST,true);platform.poll();check(platform.pad(0).buttons==Square && !platform.pad(1).buttons,"Normal single-player assignment");
    {BattleInputScope scope(platform);check(!platform.pad(0).buttons && platform.pad(1).buttons==Square,"Keyboard/controller separation");
        {BattleInputScope nested(platform);check(platform.pad(1).buttons==Square,"Nested battle assignment");}
        check(platform.pad(1).buttons==Square,"Nested assignment restoration");}
    check(platform.pad(0).buttons==Square,"Single-player assignment restoration");
    button(SDL_GAMEPAD_BUTTON_WEST,false);platform.poll();
    BattleScreen screen(platform,argv[1]);BattleScreenOptions select;select.fast=true;select.max_frames=80;
    select.before_frame=[&](unsigned f){
        if(f==3 || f==4)button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==3);
        if(f==5 || f==25 || f==45 || f==65)key(SDL_SCANCODE_X,true);
        if(f==6 || f==26 || f==46 || f==66)key(SDL_SCANCODE_X,false);
        if(f==7 || f==25 || f==45 || f==65)button(SDL_GAMEPAD_BUTTON_SOUTH,true);
        if(f==8 || f==26 || f==46 || f==66)button(SDL_GAMEPAD_BUTTON_SOUTH,false);
    };
    select.observe=[](unsigned f,const BattleSelection& menu,const Image&){if(f==6)check(menu.player(0).step==1 && menu.player(1).step==0,"Keyboard confirmed controller player");};
    auto selected=screen.run(select);check(selected.action==BattleScreenAction::Ready && selected.players[0].maker==0 && selected.players[1].maker==1,"Independent one-controller selection");
    for(auto& p:selected.players){p.mode=2;p.course=0;}
    key(SDL_SCANCODE_X,false);button(SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    BattleOptions options;options.fast=true;options.max_frames=310;unsigned frozen=0;
    options.before_frame=[&](unsigned f){
        if(f==1){key(SDL_SCANCODE_X,true);button(SDL_GAMEPAD_BUTTON_SOUTH,true);}
        if(f==285 || f==286)button(SDL_GAMEPAD_BUTTON_START,f==285);
        if(f==292 || f==293)key(SDL_SCANCODE_RETURN,f==292);
    };
    options.observe=[&](unsigned f,const BattleRace& race,const Image&,bool paused){
        if(f==284)frozen=race.timing().elapsed_ms();
        if(f>=285 && f<=292)check(paused==(f<292) && race.timing().elapsed_ms()==frozen,"Single-controller pause/resume");
        if(f==310)for(const auto& car:race.cars())check(car.phys.fwd_speed!=0,"Keyboard/controller failed to drive both cars");
    };
    check(run_battle_race(platform,argv[1],selected.players,options)==RaceAction::FrameLimit,"One-controller race");
    key(SDL_SCANCODE_X,false);platform.poll();check(platform.pad(0).buttons==Cross && !platform.pad(1).buttons,"Race did not restore menu assignment");
    // Disconnect a controller during a battle scope; stale held controls must clear.
    {BattleInputScope scope(platform);SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(id),"Detach controller");platform.poll();
        check(!platform.pad(0).buttons && !platform.pad(1).buttons,"Disconnected controller retained controls");}
    check(platform.queued_audio_frames()==0,"Race sound cleanup");
    std::cout<<"PASS: keyboard plus one SDL controller selects/drives separate players, shared pause, nested scope restoration and disconnect clears controls\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
