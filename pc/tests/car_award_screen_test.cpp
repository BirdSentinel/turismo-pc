#include "car_award_screen.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void input(SDL_Joystick* joystick,bool down){if(joystick){check(SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_SOUTH,down),"Set button");SDL_UpdateJoysticks();}
    else {SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=SDL_SCANCODE_X;e.key.down=down;check(SDL_PushEvent(&e),"Inject key");}}
void run(Platform& platform,const char* data,const char* captures,SDL_Joystick* joystick){
    CarAwardScreenOptions options;options.fast=true;options.max_frames=90;unsigned frames=0,audio_frames=0;std::uint64_t energy=0;
    input(joystick,true);platform.poll();options.before_frame=[&](unsigned f){if(f==2 || f==71)input(joystick,false);if(f==3 || f==73)input(joystick,true);};
    options.observe=[&](unsigned f,unsigned phase,const Image& image){frames=f;check(phase==std::min(f,60u) && image.width==320 && image.height==240,"Car award gate/resolution");
        if(f==70 && !joystick)platform.save_frame(std::filesystem::path(captures)/"car-award.bmp");};
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){++audio_frames;for(auto sample:pcm)energy+=std::abs(int(sample));};
    auto result=run_car_award_screen(platform,data,options);
    check(result.status==PrizeScreenStatus::Destination && result.destination==PrizeDestination::Exit && frames==73,"Car award early/held confirm gating");
    check(audio_frames==frames && energy>0 && platform.queued_audio_frames()==0,"Car award audio cleanup");input(joystick,false);platform.poll();
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");std::filesystem::create_directories(argv[2]);
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;run(platform,argv[1],argv[2],nullptr);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Car award controller";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");
    run(platform,argv[1],argv[2],joystick);SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach controller");platform.poll();
    CarAwardScreenOptions options;options.fast=true;options.max_frames=2;
    check(run_car_award_screen(platform,argv[1],options).status==PrizeScreenStatus::FrameLimit,"Car award frame limit");
    options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_car_award_screen(platform,argv[1],options).status==PrizeScreenStatus::Closed && platform.queued_audio_frames()==0,"Car award close cleanup");
    std::cout<<"PASS: original car award text/flash, 60-frame gate, keyboard/gamepad input, confirm sound and cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
