#include "championship_points_screen.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);std::filesystem::create_directories(argv[2]);
    std::array<unsigned,6> cars{};cars[0]=system.car_index("tspnn");auto opponents=select_championship_opponents(system,0,cars[0],0,12345);
    for(unsigned i=1;i<6;++i)cars[i]=opponents[i-1].car_id;
    ChampionshipTable table(system,cars,{12,9,6,3,2,1},{1,2,3,4,5,0});unsigned runs=0;
    for(bool controller:{false,true}){
        SDL_JoystickID device=0;SDL_Joystick* joystick=nullptr;
        if(controller){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Championship points controller";
            device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach controller");platform.poll();joystick=SDL_OpenJoystick(device);check(joystick!=nullptr,"Open controller");check(platform.gamepad_id()==device,"Scripted controller must occupy player one");}
        auto confirm=[&](bool down){if(joystick){check(SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_SOUTH,down),"Set controller");SDL_UpdateJoysticks();}
            else{SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=SDL_SCANCODE_X;e.key.down=down;check(SDL_PushEvent(&e),"Set keyboard");}};
        for(bool fast_pages:{false,true}){
            confirm(true);platform.poll();ChampionshipPointsOptions options;options.fast=true;options.max_frames=330;
            unsigned frames=0,point_frames=0,total_frames=0,awards=0;unsigned last_phase=11;
            options.before_frame=[&](unsigned f){if(fast_pages){confirm(f==50 || f==100 || f==102);}else if(f==310)confirm(false);else if(f==312)confirm(true);};
            options.observe=[&](unsigned f,const ChampionshipFinishSequence& seq,const Image& image){frames=f;
                check(image.width==320 && image.height==240 && seq.selection()==1,"Points screen layout/selection");
                if(seq.page()==ChampionshipFinishPage::Points)++point_frames;else ++total_frames;
                if(last_phase==11 && seq.phase()==12)++awards;last_phase=seq.phase();
                if(f==49 && !controller && fast_pages)platform.save_frame(std::filesystem::path(argv[2])/"points-live-addition.bmp");
                if(f==101 && !controller && fast_pages)platform.save_frame(std::filesystem::path(argv[2])/"points-live-total.bmp");
            };
            check(run_championship_points_screen(platform,argv[1],table,options)==ChampionshipPointsAction::Next,"Points screen did not continue");
            check(frames==(fast_pages?102u:312u) && point_frames==(fast_pages?49u:149u) && total_frames>0 && awards==1,"Original page timing/held input mismatch");
            check(platform.queued_audio_frames()==0,"Points audio leak");confirm(false);platform.poll();++runs;
        }
        if(joystick){SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(device),"Detach controller");platform.poll();}
    }
    ChampionshipPointsOptions limited;limited.fast=true;limited.max_frames=2;
    check(run_championship_points_screen(platform,argv[1],table,limited)==ChampionshipPointsAction::FrameLimit,"Points frame limit");
    limited.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_championship_points_screen(platform,argv[1],table,limited)==ChampionshipPointsAction::Closed && platform.queued_audio_frames()==0,"Points close cleanup");
    std::cout<<"PASS: "<<runs<<" keyboard/gamepad point-screen flows, held confirm isolation, automatic/manual pages, native resolution, close/frame limits and audio cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
