#include "license_menu_screen.hpp"
#include "license_records.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Records key");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);std::filesystem::create_directories(argv[2]);Bytes save(46048);
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test)for(unsigned rank=0;rank<7;++rank){RecordEntry entry{};std::string name="G"+std::to_string(group)+"T"+std::to_string(test)+"R"+std::to_string(rank);std::copy(name.begin(),name.end(),entry.name);if(rank==6)std::fill_n(entry.name,12,'L');entry.time=10000+group*10000+test*1000+rank*100;entry.id=65535;std::memcpy(save.data()+license_records_offset+(group*8+test)*224+rank*28,&entry,28);}
    const auto original=save;PrimitiveRenderer renderer;MenuRenderer painter(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test){LicenseRecordsMenu records(argv[1],system,save,group,test);records.update();check(records.test()==test && records.center_row()==2,"Record menu initial test/window");records.draw(painter,1);platform.present(renderer.read_display(0,0,320,240));
        if(test==0)platform.save_frame(std::filesystem::path(argv[2])/("records-"+std::to_string(group)+".bmp"));
        for(unsigned n=0;n<12;++n)records.update(0,0x40);check(records.center_row()==6,"Record bottom scroll limit");records.draw(painter,20);
        auto step=records.update(0x20);check(!step.back && records.test()==(test+1)%8 && step.sounds==std::vector<unsigned>{1},"Record tab wrap");for(unsigned n=0;n<12;++n)records.update();records.update(0,0x80);check(records.test()==test,"Repeated record tab input");
        check(records.update(0x1000).back,"Record cancel");
    }
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="License records controller";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach records pad");platform.poll();auto* stick=SDL_OpenJoystick(device);check(stick,"Open records pad");
    for(unsigned controller=0;controller<2;++controller)for(unsigned group=0;group<3;++group){
        auto set=[&](SDL_Scancode code,SDL_GamepadButton button,bool down){if(controller)check(SDL_SetJoystickVirtualButton(stick,button,down),"Records pad input");else key(code,down);};
        std::array<std::uint8_t,8> ranks{};LicenseMenu menu(group,0,1,ranks);LicenseMenuScreenOptions options;options.fast=true;options.max_frames=40;options.records=save;unsigned records_seen=0;bool returned=false;
        options.before_frame=[&](unsigned f){set(SDL_SCANCODE_DOWN,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==2 || f==4 || f==6 || f==8);set(SDL_SCANCODE_X,SDL_GAMEPAD_BUTTON_SOUTH,f>=10 && f<=13);set(SDL_SCANCODE_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_RIGHT,f==16);set(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,f==30 || f==34);SDL_UpdateJoysticks();};
        options.observe_records=[&](unsigned f,const LicenseRecordsMenu& records,const Image& image){check(image.width==320 && image.height==240,"Record resolution");++records_seen;if(f==28){check(records.test()==1,"Live record tab selection");platform.save_frame(std::filesystem::path(argv[2])/("records-live-"+std::to_string(controller)+"-"+std::to_string(group)+".bmp"));}};
        options.observe=[&](unsigned f,const LicenseMenu& current,const Image&){if(f==31){check(current.scroll().selected==4,"Lost parent selection");returned=true;}};
        auto result=run_license_menu_screen(platform,argv[1],menu,options);check(result.status==LicenseMenuScreenStatus::Command && result.action==LicenseMenuAction::Exit && records_seen>=18 && returned && platform.queued_audio_frames()==0,"Records submenu/held confirm/return/audio");
        set(SDL_SCANCODE_V,SDL_GAMEPAD_BUTTON_NORTH,false);SDL_UpdateJoysticks();platform.poll();
    }
    SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(device),"Detach records pad");check(save==original,"Record viewer mutated save");
    std::cout<<"PASS: all 24 license record tables, original tabs/scrolling, bounded full-width names/no-car rows, six keyboard/gamepad submenu roundtrips and unchanged save\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}

