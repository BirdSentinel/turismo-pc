#include "owned_part_screen.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
SDL_Joystick* pad=nullptr;
void input(SDL_Scancode key,SDL_GamepadButton button,bool down){if(pad){check(SDL_SetJoystickVirtualButton(pad,button,down),"Set gamepad button");SDL_UpdateJoysticks();}
    else {SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=key;event.key.down=down;check(SDL_PushEvent(&event),"Push key");}}
int main(int argc,char** argv){try{check(argc==3,"Need data/captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;CarDatabase db{std::filesystem::path(argv[1])};Bytes state(46048);SimulationState inventory(state);inventory.enter();std::filesystem::create_directories(argv[2]);unsigned flows=0;
    for(bool controller:{false,true}){SDL_JoystickID device=0;if(controller){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Owned parts test";
        device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach controller");platform.poll();pad=SDL_OpenJoystick(device);check(pad!=nullptr,"Open controller");}
    for(unsigned type:{34u,16u,17u,33u,31u,32u,20u,35u,27u,23u,22u,18u,29u,26u,24u}){
        std::fill_n(state.begin()+10092,1064,255);CarSettings original{};unsigned target=0;
        for(unsigned id=1;id<=db.row_count(0) && !target;++id){auto row=db.row(0,id);std::copy_n(row.begin(),96,original.begin());if(!(original[0] || (original[1]&15)))continue;
            auto choices=owned_part_choices(db,inventory,original,type);for(unsigned i=1;i<choices.size();++i)if(choices[i].enabled)target=i;}
        check(target>0,"Missing owned part fixture");auto car=original,expected=car;check(fit_owned_part(db,inventory,expected,type,target),"Expected fit failed");auto before=state;
        auto confirm=[](bool down){input(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,down);};auto cancel=[](bool down){input(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,down);};
        OwnedPartScreenOptions options;options.fast=true;unsigned end=target*2+10;options.max_frames=end+2;confirm(true);platform.poll();
        options.before_frame=[&](unsigned f){if(f==2)confirm(false);if(f>=3 && f<3+target*2)input(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f%2==1);if(f==end)confirm(true);};
        options.observe=[&](unsigned f,unsigned selected,std::span<const OwnedPartChoice> choices,const Image& image){check(image.width==320 && image.height==240,"Wrong part screen resolution");
            if(type==27 || type==35){unsigned lit=0;for(unsigned y=100;y<180;++y)for(unsigned x=180;x<275;++x)if(image.pixels[y*320+x]&0xffffff)++lit;
                check(lit>200,"Missing owned-part comparison chart");}
            if(f<end)check(car==original,"Part installed before confirmation");if(f==end-1){check(selected==target && choices[selected].enabled,"Wrong stage selected");if(!controller)platform.save_frame(std::filesystem::path(argv[2])/("part-"+std::to_string(type)+".bmp"));}};
        check(run_owned_part_screen(platform,argv[1],inventory,car,type,options)==OwnedPartResult::Applied && car==expected,"Live part selection/fit failed");
        check(state==before && platform.queued_audio_frames()==0,"Part screen altered inventory/credits or leaked audio");confirm(false);platform.poll();++flows;
        std::fill_n(state.begin()+10092,1064,0);car=original;options.max_frames=10;options.before_frame=[&](unsigned f){if(f==2 || f==3)input(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==2);if(f==4 || f==5)confirm(f==4);if(f==7)cancel(true);};
        options.observe=[&](unsigned f,unsigned selected,std::span<const OwnedPartChoice> choices,const Image&){if(f>=3)check(selected==1 && !choices[1].enabled && car==original,"Disabled unowned row selected or installed");};
        check(run_owned_part_screen(platform,argv[1],inventory,car,type,options)==OwnedPartResult::Cancelled && car==original,"Unavailable part/cancel flow");cancel(false);platform.poll();++flows;
    }
    if(controller){SDL_CloseJoystick(pad);pad=nullptr;check(SDL_DetachVirtualJoystick(device),"Detach controller");platform.poll();}}
    std::cout<<"PASS: "<<flows<<" keyboard/gamepad owned-part apply and disabled/cancel flows across all 15 categories; held input, 320x240 labels/help, save isolation and cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
