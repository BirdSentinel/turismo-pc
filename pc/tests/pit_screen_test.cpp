#include "pit_screen.hpp"
#include "xa_player.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void input(SDL_Joystick* joystick,SDL_Scancode key,SDL_GamepadButton button,bool down){
    if(joystick){check(SDL_SetJoystickVirtualButton(joystick,button,down),"Set virtual button");SDL_UpdateJoysticks();}
    else {SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=key;e.key.down=down;check(SDL_PushEvent(&e),"Inject key");}
}
void run(Platform& platform,const std::filesystem::path& data,SDL_Joystick* joystick){
    auto confirm=[&](bool down){input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,down);};
    auto left=[&](bool down){input(joystick,SDL_SCANCODE_LEFT,SDL_GAMEPAD_BUTTON_DPAD_LEFT,down);};
    auto right=[&](bool down){input(joystick,SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,down);};
    for(bool final:{false,true})for(unsigned row:{0u,1u,4u}){
        PitMenu menu(final,0);for(unsigned i=0;i<row;++i)menu.update(0x40);
        confirm(true);platform.poll();unsigned frames=0,audio_frames=0;std::uint64_t energy=0;
        PitScreenOptions options;options.fast=true;options.max_frames=50;
        SystemData system(data);XaMusicPlayer reference(data/"MUSIC.XA",system.music_tracks);reference.play(16,true);unsigned remainder=0;
        options.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
            remainder+=44100*1001;auto expected=reference.render(remainder/60000);remainder%=60000;
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Pit dialog music continuity/track mismatch");
        };
        options.before_frame=[&](unsigned frame){
            if(frame==3 || frame==6 || frame==21){confirm(false);left(false);}
            if(frame==5)confirm(true);
            if(frame==20){if(row!=1)left(true);confirm(true);}
            if(frame==36){right(true);confirm(true);}
        };
        options.observe=[&](unsigned frame,const PitMenu& state,const Image& image){frames=frame;
            check(image.width==320 && image.height==240,"Pit native resolution");
            if(frame<=2)check(state.submenu()==0,"Held entry confirm opened dialog");
            if(frame==5)check(state.choice() && state.choice()->countdown>0,"Choice slide not opened");
            if(frame==20 && row==0)check(state.submenu()==2,"Start did not open transmission");
        };
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){++audio_frames;
            check(pcm.size()==1470 || pcm.size()==1472,"Pit audio cadence");for(auto sample:pcm)energy+=std::abs(int(sample));};
        auto result=run_pit_screen(platform,data,menu,"Toyota Supra RZ","High Speed Ring",options);
        check(platform.queued_music_frames()==0,"Pit music retained on exit");
        auto expected=row==0?(final?PitAction::StartFinal:PitAction::StartQualifying):row==1?PitAction::Practice:final?PitAction::Exit:PitAction::SkipQualifying;
        check(result.status==PitScreenStatus::Command && result.action==expected,"Live pit route");
        check(menu.transmission()==(row==0?1u:0u),"Live pit transmission");
        check(frames==audio_frames && energy>0 && platform.queued_audio_frames()==0,"Pit audio or cleanup");
        confirm(false);left(false);right(false);platform.poll();
    }
    PitMenu navigation(false,4);PitScreenOptions nav;nav.fast=true;nav.max_frames=24;
    nav.before_frame=[&](unsigned frame){
        if(frame==1 || frame==18)input(joystick,SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,true);
        if(frame==16 || frame==19)input(joystick,SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,false);
        if(frame==17 || frame==20)confirm(true);
        if(frame==18)confirm(false);
    };
    nav.observe=[&](unsigned frame,const PitMenu& state,const Image&){
        if(frame==15 || frame==17)check(state.selected()==2 && state.submenu()==0,"Directional repeat or restricted setup failed");};
    auto grid=run_pit_screen(platform,data,navigation,"Car","Course",nav);
    check(grid.status==PitScreenStatus::Command && grid.action==PitAction::Grid,"Live pit navigation to grid");
    confirm(false);platform.poll();
}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    // Keep physical controllers from taking ownership of the synthetic test input.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;run(platform,argv[1],nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Pit screen controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");
    run(platform,argv[1],joystick);SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach controller");platform.poll();
    PitMenu menu(false,0);PitScreenOptions options;options.fast=true;options.max_frames=2;
    check(run_pit_screen(platform,argv[1],menu,"Car","Course",options).status==PitScreenStatus::FrameLimit && platform.queued_audio_frames()==0,"Pit frame-limit cleanup");
    options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_pit_screen(platform,argv[1],menu,"Car","Course",options).status==PitScreenStatus::Closed && platform.queued_audio_frames()==0,"Pit close cleanup");
    std::cout<<"PASS: twelve live keyboard/gamepad qualifying/final pit workflows, held entry confirm, AT/MT, practice, skip/exit, original sound effects and cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
