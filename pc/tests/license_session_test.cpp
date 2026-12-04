#include "license_ui.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Session key event");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="License session test";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach session pad");platform.poll();auto* stick=SDL_OpenJoystick(device);check(stick,"Open session pad");
    for(unsigned controller=0;controller<2;++controller){
        auto set=[&](SDL_Scancode code,SDL_GamepadButton button,bool down){if(controller)check(SDL_SetJoystickVirtualButton(stick,button,down),"Session pad button");else key(code,down);};
        auto input=[&](bool back,bool down,bool confirm,bool cancel,bool right){
            set(SDL_SCANCODE_BACKSPACE,SDL_GAMEPAD_BUTTON_BACK,back);set(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,down);set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,confirm);set(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,cancel);set(SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,right);SDL_UpdateJoysticks();
        };
        Bytes state(46048);SimulationState game(state);game.enter();const auto initial=state;
        unsigned attempts=0,menus=0,child_frames=0;bool parent_restored=false;
        LicenseSessionOptions options;options.attempt.race.fast=true;options.attempt.race.max_frames=12;
        options.attempt.race.before_frame=[&](unsigned f){if(f==1)++attempts;input(f==3,false,false,false,false);};
        options.menu.fast=true;options.menu.max_frames=40;
        options.menu.before_frame=[&](unsigned f){
            if(f==1)++menus;
            if(menus==1)input(false,false,f==4,false,false);
            else if(menus==2)input(false,f==2,f==4,false,false);
            else input(false,f==2 || f==4 || f==6,f>=8 && f<=11,f==26 || f==30,f==14);
        };
        options.menu.observe=[&](unsigned f,const LicenseMenu& menu,const Image&){
            check(menu.state().test==(menus==3?1:0),"Retry/change used wrong exam");
            check(game.day()==menus+1,"Menu re-entry changed day");
            check((menu.scroll().items[0].flags&0x40) && (menu.scroll().items[3].flags&0x40),"Unsupported replay commands enabled");
            if(menus==3 && f==27){check(menu.scroll().selected==4,"Records lost parent selection");parent_restored=true;}
        };
        options.menu.observe_records=[&](unsigned f,const LicenseRecordsMenu& records,const Image&){++child_frames;if(f==20)check(records.test()==2,"Live session records did not change tab");};
        check(run_license_session(platform,argv[1],game,0,0,options)==RaceAction::Back,"Session did not exit");
        check(attempts==3 && menus==3 && child_frames>=15 && parent_restored,"Retry/change/records flow incomplete");
        check(game.day()==4 && game.car_count()==0 && game.credits()==10000,"Abort session progression");
        auto expected=initial;expected[72]=4;check(state==expected,"Aborted sessions modified records or unrelated save bytes");
        check(platform.queued_audio_frames()==0,"Session leaked audio");input(false,false,false,false,false);platform.poll();
        LicenseSessionOptions limited;limited.attempt.race.fast=true;limited.attempt.race.max_frames=1;
        check(run_license_session(platform,argv[1],game,0,0,limited)==RaceAction::FrameLimit,"Attempt frame limit swallowed");
        limited.attempt.race.max_frames=4;limited.attempt.race.before_frame=[&](unsigned f){input(f==3,false,false,false,false);};limited.menu.fast=true;limited.menu.max_frames=1;
        check(run_license_session(platform,argv[1],game,0,0,limited)==RaceAction::FrameLimit,"Menu frame limit swallowed");
        input(false,false,false,false,false);platform.poll();
        LicenseSessionOptions replay_session;replay_session.attempt.race.fast=true;replay_session.attempt.race.max_frames=12;replay_session.attempt.race.license_briefing=false;
        replay_session.attempt.race.before_frame=[&](unsigned f){input(f==6,false,f<6,false,false);};
        replay_session.playback.fast=true;replay_session.playback.max_frames=20;unsigned played=0,visits=0;
        replay_session.playback.observe=[&](unsigned,const CarSlot&,const Image&){++played;};
        replay_session.replay_directory=std::filesystem::path(argv[1]).parent_path()/"pc/test-output/license"/("controller-replay-"+std::to_string(SDL_GetTicksNS()));
        replay_session.menu.fast=true;replay_session.menu.max_frames=20;
        replay_session.menu.before_frame=[&](unsigned f){if(f==1)++visits;input(false,visits==2 && (f==2 || f==4 || f==6),visits==1?f==4:visits==2 && f==8,visits==3 && f==4,false);};
        replay_session.browser.fast=true;replay_session.browser.max_frames=10;replay_session.browser.before_frame=[&](unsigned f){input(false,false,f==3,false,false);};
        const auto old_day=game.day();auto expected_replay_state=state;expected_replay_state[72]=std::uint8_t(old_day+1);
        check(run_license_session(platform,argv[1],game,0,0,replay_session)==RaceAction::Back && visits==3 && played==5,"Replay/save menu roundtrip failed");
        check(state==expected_replay_state,"Replay/save changed progression");
        unsigned files=0;std::filesystem::path saved_path;SystemData system(argv[1]);
        for(const auto& file:std::filesystem::directory_iterator(replay_session.replay_directory)){saved_path=file.path();++files;}
        check(files==1,"Replay browser did not save exactly one file");auto saved=read_replay_file(saved_path,system);check(saved.license && saved.license->group==0 && saved.license->test==0 && !saved.total_ms,"Saved aborted license metadata");
        std::filesystem::remove(saved_path);std::filesystem::remove(replay_session.replay_directory);
        input(false,false,false,false,false);platform.poll();
    }
    SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(device),"Detach session pad");
    std::cout<<"PASS: live license abort/retry/change/records/exit with keyboard and virtual pad, exact save isolation and frame limits\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
