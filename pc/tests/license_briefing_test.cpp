#include "race.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Briefing keyboard input");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};std::filesystem::create_directories(argv[2]);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="License briefing controller";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach controller");platform.poll();auto* stick=SDL_OpenJoystick(device);check(stick,"Open controller");
    for(unsigned controller=0;controller<2;++controller)for(unsigned gear=0;gear<2;++gear){
        auto set=[&](SDL_Scancode code,SDL_GamepadButton button,bool down){if(controller)check(SDL_SetJoystickVirtualButton(stick,button,down),"Briefing controller input");else key(code,down);};
        // Opening while confirm is held must leave the description visible.
        set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();platform.poll();
        RaceOptions options;options.license=LicenseRace{0,0};options.fast=true;options.max_frames=12;bool selected=false;
        LongVector previous_camera{};
        options.observe_camera=[&](unsigned f,const CourseView& view,unsigned,bool in_car){if(f<8){check(!in_car && view.focal==214 && view.center_y==104,"Briefing orbit projection");if(f>1)check(view.position!=previous_camera,"Briefing camera did not orbit");}previous_camera=view.position;};
        options.before_frame=[&](unsigned f){
            set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,f<3 || f==8);
            set(SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,gear && f==5);
            SDL_UpdateJoysticks();
        };
        options.observe=[&](unsigned f,const CarSlot& slot,const Image& image){check(image.width==320 && image.height==240,"Briefing native resolution");
            if(f<8)check(slot.phys.cfg.transmission==0 && slot.phys.fwd_speed==0,"Held confirm skipped briefing or advanced physics");
            if(f==6)platform.save_frame(std::filesystem::path(argv[2])/("briefing-"+std::to_string(controller)+"-"+std::to_string(gear)+".bmp"));
            if(f==9){check(slot.phys.cfg.transmission==gear,"Selected transmission not applied to live car");selected=true;}
        };
        check(run_race(platform,argv[1],resolve_license_race(system,db,0,0),options)==RaceAction::FrameLimit && selected,"Briefing did not start");
        set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);set(SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,false);SDL_UpdateJoysticks();platform.poll();
        check(platform.queued_audio_frames()==0,"Briefing retained audio");
    }
    SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(device),"Detach controller");
    std::cout<<"PASS: AT/MT live briefing with keyboard and virtual gamepad, held-confirm isolation, frozen physics and native resolution\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
