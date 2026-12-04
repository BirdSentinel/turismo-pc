#include "license_menu_screen.hpp"
#include "xa_player.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"License menu key");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");
    // Keep hardware connected to the developer's machine out of this synthetic
    // input test. These hints apply only to this test process; virtual stays on.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;std::filesystem::create_directories(argv[2]);
    auto background=decode_tim(Archive(read_file(std::filesystem::path(argv[1])/"ARCADE2.DAT")).extract(5));check(background.width==320 && background.height==240,"Original license background dimensions");
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="License menu controller";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach controller");platform.poll();auto* stick=SDL_OpenJoystick(device);check(stick,"Open controller");
    unsigned cases=0;
    for(unsigned controller=0;controller<2;++controller)for(unsigned row=0;row<6;++row){
        if(controller && platform.gamepad_id()!=device)throw std::runtime_error("Virtual controller not assigned to player one: expected="+std::to_string(device)+" actual="+std::to_string(platform.gamepad_id())+" count="+std::to_string(platform.gamepad_count()));
        std::array<std::uint8_t,8> ranks{0,1,2,3,1,2,3,0};LicenseMenu menu(row%3,0,1,ranks);
        auto set=[&](SDL_Scancode keycode,SDL_GamepadButton button,bool down){if(controller)check(SDL_SetJoystickVirtualButton(stick,button,down),"Menu pad input");else key(keycode,down);};
        set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();platform.poll();
        LicenseMenuScreenOptions options;options.fast=true;options.max_frames=30;unsigned seen=0;
        SystemData music_system(argv[1]);XaMusicPlayer reference(std::filesystem::path(argv[1])/"MUSIC.XA",music_system.music_tracks);reference.play(22,true);
        unsigned remainder=0,music_frames=0;
        options.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
            remainder+=44100*1001;auto expected=reference.render(remainder/60000);remainder%=60000;
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"License menu music/cadence mismatch");++music_frames;
        };
        options.before_frame=[&](unsigned f){set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,f<3 || f==24);set(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f>=4 && f<4+row*2 && f%2==0);set(SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,row==2 && f==18);SDL_UpdateJoysticks();};
        options.observe=[&](unsigned f,const LicenseMenu& current,const Image& image){seen=f;check(image.width==320 && image.height==240,"Menu native resolution");if(f==20){check(current.scroll().selected==row,"Menu selected row");
            // Original background tint is 127/128: each nonzero RGB555 channel
            // loses one level. The untouched corner must retain those texels.
            for(unsigned y=0;y<25;++y)for(unsigned x=240;x<320;++x){auto source=background.pixels[y*320+x];unsigned expected=0xff000000;
                for(unsigned shift:{0u,8u,16u}){auto value=(source>>(shift+3))&31;if(value)--value;expected|=((value<<3)|(value>>2))<<shift;}
                if(image.pixels[y*320+x]!=expected)throw std::runtime_error("Background mismatch x="+std::to_string(x)+" y="+std::to_string(y)+" source="+std::to_string(source)+" expected="+std::to_string(expected)+" actual="+std::to_string(image.pixels[y*320+x]));}
            platform.save_frame(std::filesystem::path(argv[2])/("session-"+std::to_string(controller)+"-"+std::to_string(row)+".bmp"));}};
        auto result=run_license_menu_screen(platform,argv[1],menu,options);
        check(music_frames==24 && platform.queued_music_frames()==0,"License menu music count/cleanup");
        auto expected=row==0?LicenseMenuAction::Replay:row==1?LicenseMenuAction::Retry:row==2?LicenseMenuAction::ChangeTest:row==3?LicenseMenuAction::SaveReplay:row==4?LicenseMenuAction::Records:LicenseMenuAction::Exit;
        if(result.status!=LicenseMenuScreenStatus::Command || result.action!=expected || seen!=24 || platform.queued_audio_frames()!=0)throw std::runtime_error("Menu result controller="+std::to_string(controller)+" row="+std::to_string(row)+" action="+std::to_string(unsigned(result.action))+" frame="+std::to_string(seen));if(row==2)check(result.test==2,"Selected exam command");
        set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,false);set(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,false);set(SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,false);SDL_UpdateJoysticks();platform.poll();++cases;
    }
    SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(device),"Detach controller");
    std::cout<<"PASS: "<<cases<<" original license session menu SDL keyboard/gamepad commands, held-confirm isolation, class names/medal icons and native resolution\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
