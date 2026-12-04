#include "prize_screen.hpp"
#include "xa_player.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void input(SDL_Joystick* joystick,SDL_Scancode key,SDL_GamepadButton button,bool down){
    if(joystick){check(SDL_SetJoystickVirtualButton(joystick,button,down),"Set virtual button");SDL_UpdateJoysticks();}
    else {SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=key;e.key.down=down;check(SDL_PushEvent(&e),"Inject key");}
}
void run(Platform& platform,const std::filesystem::path& data,const std::filesystem::path& captures,SDL_Joystick* joystick){
    for(unsigned flags=0;flags<4;++flags){PrizeMenu menu(true,0,3000,13000,flags);PrizeScreenOptions options;options.fast=true;options.max_frames=250;
        input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);platform.poll();
        unsigned prompt_frames=0,frames=0,audio_frames=0;std::uint64_t energy=0;bool skip=false,released=false,captured=false;
        SystemData system(data);XaMusicPlayer reference(data/"MUSIC.XA",system.music_tracks);reference.play(flags&1?19:20,true);
        unsigned music_frames=0,remainder=0;
        options.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
            remainder+=44100*1001;auto expected=reference.render(remainder/60000);remainder%=60000;
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Prize song/continuous PCM mismatch");++music_frames;
        };
        options.before_frame=[&](unsigned){
            if(skip && !released){input(joystick,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,false);released=true;}
            if(menu.state().phase==130 && !skip){input(joystick,SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,true);skip=true;}
            if(menu.state().phase==170){++prompt_frames;
                if(prompt_frames==3)input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);
                if(prompt_frames==4)input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);}
        };
        options.observe=[&](unsigned frame,const PrizeState& state,const Image& image){frames=frame;
            check(image.width==320 && image.height==240,"Prize screen resolution");
            if(state.phase==110){check(state.remaining==3000,"Prize amount changed before countdown");
                if(!joystick && flags==0){platform.save_frame(captures/"prize-live-countdown.bmp");captured=true;}}
            if(state.phase==170)check(state.remaining==0 && state.total==13000,"Prize total after animation");};
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){++audio_frames;check(pcm.size()==1470 || pcm.size()==1472,"Prize audio cadence");for(auto sample:pcm)energy+=std::abs(int(sample));};
        auto result=run_prize_screen(platform,data,menu,options);
        auto destination=flags&1?PrizeDestination::Congratulations:flags&2?PrizeDestination::CarAward:PrizeDestination::Exit;
        check(result.status==PrizeScreenStatus::Destination && result.destination==destination,"Prize live destination");
        check(prompt_frames==4 && skip && released && frames==audio_frames && energy>0,"Prize held/skip input or sound effects failed");
        check(music_frames==frames && platform.queued_music_frames()==0,"Prize music pump/cleanup");
        if(!joystick && flags==0)check(captured,"Prize countdown capture missed");
        check(platform.queued_audio_frames()==0,"Prize destination leaked audio");input(joystick,SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
    }
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");std::filesystem::create_directories(argv[2]);
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    for(bool final:{false,true})for(unsigned rank=0;rank<6;++rank)for(unsigned flags=0;flags<4;++flags){PrizeMenu menu(final,rank,100,1000,flags);check(menu.music_track()==((flags&1)?19u:rank==0?20u:21u),"Original prize placing/flags music selection");}
    Platform platform;run(platform,argv[1],argv[2],nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Prize screen controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");
    run(platform,argv[1],argv[2],joystick);SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach controller");platform.poll();
    PrizeMenu menu(false,0,100,10000);PrizeScreenOptions options;options.fast=true;options.max_frames=2;
    check(run_prize_screen(platform,argv[1],menu,options).status==PrizeScreenStatus::FrameLimit && platform.queued_audio_frames()==0,"Prize frame-limit cleanup");
    options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_prize_screen(platform,argv[1],menu,options).status==PrizeScreenStatus::Closed && platform.queued_audio_frames()==0,"Prize close cleanup");
    std::cout<<"PASS: eight live prize animations, keyboard/gamepad held-confirm and skip input, all destinations, original sound effects, 320x240 output and cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
