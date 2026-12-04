#include "battle_race.hpp"
#include "result_menu.hpp"
#include "quick_screen.hpp"
#include "replay_browser.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");
    // Reserve both player slots for this test's virtual pads.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;
    std::array<SDL_JoystickID,2> ids;std::array<SDL_Joystick*,2> sticks;
    for(unsigned i=0;i<2;++i){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;
        desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name=i?"Battle result second":"Battle result first";
        ids[i]=SDL_AttachVirtualJoystick(&desc);check(ids[i]!=0,"Attach controller");sticks[i]=SDL_OpenJoystick(ids[i]);check(sticks[i]!=nullptr,"Open controller");}
    auto button=[&](SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(sticks[1],b,down),"Set P2 button");SDL_UpdateJoysticks();};
    platform.poll();SystemData system(argv[1]);std::array<ArcadeRaceSelection,2> players;for(auto& p:players)p.mode=2;players[1].maker=1;
    auto requests=resolve_battle_race(system,players);std::filesystem::create_directories(argv[2]);
    for(unsigned winner=0;winner<2;++winner){ResultSummary summary;summary.record_mask=winner;summary.total=121234;
        ResultMenuOptions options;options.fast=true;options.max_frames=130;unsigned seen=0;
        options.before_frame=[&](unsigned f){if(f==1 || f==125)button(SDL_GAMEPAD_BUTTON_SOUTH,f==125);};
        options.observe=[&](unsigned f,const ResultMenu& state,const Image&){seen=f;
            if(f==120){check(state.timer==118 && state.total_slide==0,"Battle result reveal");
                platform.save_frame(std::filesystem::path(argv[2])/("battle-result-"+std::to_string(winner)+".bmp"));}};
        check(run_result_menu(platform,argv[1],requests[winner],summary,options)==ResultMenuAction::Exit && seen==125,"P2 confirms winner result");
        check(platform.queued_audio_frames()==0,"Result audio cleanup");
        button(SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    }
    QuickMenu menu(2,false,0);QuickScreenOptions options;options.fast=true;options.max_frames=15;
    options.before_frame=[&](unsigned f){if(f==2 || f==3)button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==2);if(f==12)button(SDL_GAMEPAD_BUTTON_SOUTH,true);};
    options.observe=[&](unsigned f,const QuickMenuState& state,const Image&){if(f==10){check(state.menu->selected==1,"P2 selects battle retry");platform.save_frame(std::filesystem::path(argv[2])/"battle-quick.bmp");}};
    auto result=run_quick_screen(platform,argv[1],requests[0],menu,options);
    check(result.status==QuickScreenStatus::Command && result.action==QuickAction::Retry,"P2 retry command");
    button(SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    options.observe={};options.before_frame=[&](unsigned f){if(f==2)button(SDL_GAMEPAD_BUTTON_NORTH,true);};
    check(run_quick_screen(platform,argv[1],requests[0],menu,options).action==QuickAction::Exit,"P2 exits battle quick menu");
    check(platform.queued_audio_frames()==0,"Quick menu audio cleanup");
    button(SDL_GAMEPAD_BUTTON_NORTH,false);platform.poll();
    BattleReplay recording;recording.players=players;
    for(unsigned p=0;p<2;++p){ReplayInput stream;turismo::PadState pad;pad.buttons=p?Square:Cross;
        for(unsigned f=0;f<7;++f)stream.record(replay_pad(pad));stream.finish();recording.inputs[p]=stream.bytes();}
    auto directory=std::filesystem::path(argv[2])/("battle-browser-"+std::to_string(SDL_GetTicksNS()));
    ReplayBrowserOptions browser;browser.fast=true;browser.max_frames=20;
    browser.before_frame=[&](unsigned f){if(f==2)button(SDL_GAMEPAD_BUTTON_SOUTH,true);};
    auto saved=run_battle_replay_browser(platform,argv[1],directory,recording,browser);
    check(saved.action==ReplayBrowserAction::Saved && read_battle_replay_file(saved.path,system).inputs==recording.inputs,"P2 saves battle replay");
    button(SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    auto key=[](SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;SDL_PushEvent(&event);};
    browser.before_frame=[&](unsigned f){if(f==2)key(SDL_SCANCODE_X,true);};
    auto loaded=run_replay_browser(platform,argv[1],directory,nullptr,browser);
    check(loaded.action==ReplayBrowserAction::Loaded && loaded.battle && !loaded.replay && loaded.battle->inputs==recording.inputs,"Title browser loads battle replay");
    key(SDL_SCANCODE_X,false);platform.poll();
    browser.ghost_course=resolve_race(system,ArcadeRaceSelection{1}).course_id;
    browser.before_frame=[&](unsigned f){if(f==2 || f==3)key(SDL_SCANCODE_X,f==2);if(f==5 || f==6 || f==7)key(SDL_SCANCODE_V,f!=6);};
    check(run_replay_browser(platform,argv[1],directory,nullptr,browser).action==ReplayBrowserAction::Back,"Battle replay accepted as Time Attack ghost");
    check(platform.queued_audio_frames()==0,"Battle replay browser sound cleanup");
    for(unsigned i=0;i<2;++i){SDL_CloseJoystick(sticks[i]);SDL_DetachVirtualJoystick(ids[i]);}
    std::cout<<"PASS: both native battle winner screens, original reveal cadence, P2 result confirmation, retry/exit and sound cleanup\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
