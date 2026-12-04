#include "quick_screen.hpp"
#include "race_music.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void input(SDL_Joystick* joystick,SDL_Scancode key,SDL_GamepadButton button,bool down){
    if(joystick){check(SDL_SetJoystickVirtualButton(joystick,button,down),"Set virtual button");SDL_UpdateJoysticks();}
    else {SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=key;e.key.down=down;check(SDL_PushEvent(&e),"Inject key");}
}
void run(Platform& platform,const std::filesystem::path& data,unsigned mode,SDL_Joystick* joystick){
    SystemData system(data);ArcadeRaceSelection selection;selection.mode=mode;auto request=resolve_race(system,selection);
    QuickMenu menu(mode,false,0);QuickScreenOptions options;options.fast=true;options.max_frames=12;
    input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);platform.poll();
    unsigned frames=0,audio_frames=0;std::uint64_t energy=0;
    RaceMusic reference(data);reference.request(22,true);unsigned remainder=0,music_frames=0;
    options.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
        remainder+=44100*1001;auto expected=reference.render(remainder/60000);remainder%=60000;
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Quick menu original song/cadence mismatch");++music_frames;
    };
    options.before_frame=[&](unsigned frame){
        if(frame==2 || frame==4)input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);
        if(frame==3 || frame==7)input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);
        if(frame==5 || frame==6)input(joystick,SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,frame==5);
    };
    options.observe=[&](unsigned frame,const QuickMenuState& state,const Image& image){frames=frame;
        check(image.width==320 && image.height==240,"Native quick screen resolution");
        check(state.menu->selected==(frame<5?0:1),"Quick screen selection");};
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){++audio_frames;
        check(pcm.size()==1470 || pcm.size()==1472,"Menu audio cadence");for(auto sample:pcm)energy+=std::abs(int(sample));};
    auto result=run_quick_screen(platform,data,request,menu,options);
    check(result.status==QuickScreenStatus::Command && result.action==QuickAction::Retry,"Retry route");
    check(frames==7 && audio_frames==7 && energy>0,"Input edge/disabled replay/audio lifecycle");
    check(platform.queued_audio_frames()==0,"Quick screen leaked audio");
    check(music_frames==7 && platform.queued_music_frames()==0,"Quick music frame count/cleanup");
    options.observe_music={};
    // Re-enter with confirm held: keep the current row without triggering Retry again.
    options.observe={};options.before_frame=[&](unsigned frame){if(frame==3)input(joystick,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,true);};
    options.observe_audio={};result=run_quick_screen(platform,data,request,menu,options);
    check(result.status==QuickScreenStatus::Command && result.action==QuickAction::Exit,"Return from child/cancel route");
    check(menu.state().menu->selected==1,"Re-entry lost selection");
    input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);
    input(joystick,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,false);platform.poll();
}
void run_championship(Platform& platform,const std::filesystem::path& data,SDL_Joystick* joystick){
    SystemData system(data);auto request=resolve_race(system,{});request.selection.mode=3;
    for(bool next:{false,true}){QuickMenu menu(3,false,0,true,false,false,{true,false,false,next});
        QuickScreenOptions options;options.fast=true;options.max_frames=12;unsigned frames=0;
        input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);platform.poll();
        options.before_frame=[&](unsigned frame){
            if(frame==2)input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);
            if(frame==3 || frame==4)input(joystick,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,frame==3);
            if(frame==5 || frame==6 || (!next && (frame==7 || frame==8)))input(joystick,SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,(frame&1)!=0);
            if(frame==9)input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);
        };
        options.observe=[&](unsigned frame,const QuickMenuState& state,const Image& image){frames=frame;
            check(image.width==320 && image.height==240 && state.kind==6,"Championship screen format");
            if(frame==9)check(state.menu->selected==(next?1:2),"Championship screen selected wrong row");};
        auto result=run_quick_screen(platform,data,request,menu,options);
        check(result.status==QuickScreenStatus::Command && result.action==(next?QuickAction::NextRound:QuickAction::FinishSeries),"Championship screen command");
        check(frames==9 && platform.queued_audio_frames()==0,"Championship held/cancel input or audio cleanup");
        input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    }
}
void run_speed(Platform& platform,const std::filesystem::path& data,SDL_Joystick* joystick){
    SystemData system(data);auto request=resolve_race(system,{});request.selection.mode=5;
    for(unsigned kind=0;kind<3;++kind)for(unsigned row=0;row<5;++row){
        request.selection.course=kind;request.course_id=system.course_index(kind==2?"maxspeed":"TC_lisence");
        QuickMenu menu(5,true,kind,true,true,false,{true});for(unsigned i=0;i<row;++i)menu.update(Down);
        QuickScreenOptions options;options.fast=true;options.max_frames=6;unsigned frames=0;
        input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);platform.poll();
        options.before_frame=[&](unsigned frame){if(frame==2 || frame==4)input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,frame==4);};
        options.observe=[&](unsigned frame,const QuickMenuState& state,const Image& image){frames=frame;check(state.kind==kind && unsigned(state.menu->selected)==row && image.width==320 && image.height==240,"Speed screen state/resolution");};
        const QuickAction expected[]={QuickAction::Replay,QuickAction::Retry,QuickAction::SpeedRecords,QuickAction::SaveReplay,QuickAction::Exit};
        auto result=run_quick_screen(platform,data,request,menu,options);
        check(result.status==QuickScreenStatus::Command && result.action==expected[row] && frames==4,"Speed screen routing or held confirm");
        check(platform.queued_audio_frames()==0,"Speed screen audio cleanup");
        input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    }
}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");Platform platform;
    run(platform,argv[1],0,nullptr);run(platform,argv[1],1,nullptr);
    run_championship(platform,argv[1],nullptr);
    run_speed(platform,argv[1],nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Turismo quick controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();
    auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");run(platform,argv[1],6,joystick);
    run_championship(platform,argv[1],joystick);
    run_speed(platform,argv[1],joystick);
    SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach controller");platform.poll();
    SystemData system(argv[1]);auto request=resolve_race(system,{});QuickMenu menu(0,false,0);
    QuickScreenOptions options;options.fast=true;options.max_frames=2;
    check(run_quick_screen(platform,argv[1],request,menu,options).status==QuickScreenStatus::FrameLimit,"Frame limit");
    ArcadeRaceSelection tt;tt.mode=1;auto time_attack=resolve_race(system,tt);QuickMenu start(1,false,0,true,true,true);
    options.observe=[&](unsigned f,const QuickMenuState&,const Image&){if(f==1){
        std::filesystem::create_directories("test-output");platform.save_frame("test-output/time-attack-start.bmp");}};
    check(run_quick_screen(platform,argv[1],time_attack,start,options).status==QuickScreenStatus::FrameLimit,"Time Attack start rendering");
    options.observe={};
    options.before_frame=[](unsigned frame){if(frame==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_quick_screen(platform,argv[1],request,menu,options).status==QuickScreenStatus::Closed,"Window close");
    check(platform.queued_audio_frames()==0,"Closed quick screen leaked audio");
    std::cout<<"PASS: quick screen keyboard/gamepad, held-confirm suppression, disabled replay, retry/cancel, re-entry state and audio\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
