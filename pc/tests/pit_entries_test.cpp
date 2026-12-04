#include "pit_screen.hpp"
#include "championship.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
SDL_Joystick* joystick=nullptr;
void key(SDL_Scancode code,bool down){
    if(joystick){check(SDL_SetJoystickVirtualButton(joystick,code==SDL_SCANCODE_X?SDL_GAMEPAD_BUTTON_SOUTH:SDL_GAMEPAD_BUTTON_DPAD_DOWN,down),"Virtual entry input");SDL_UpdateJoysticks();}
    else {SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Entry keyboard input");}}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");std::filesystem::create_directories(argv[2]);Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    auto player=db.settings("tspnn",0);auto id=system.car_index("tspnn");auto opponents=select_championship_opponents(system,0,id,0,12345);
    auto settings=championship_opponent_settings(system,db,0,opponents);std::array<PitEntry,6> entries{};
    entries[0]={{id,0,5},db.specification(player),simulation_car_stats(db,player).peak_power,21};
    for(unsigned i=1;i<6;++i)entries[i]={opponents[i-1],db.specification(settings[i-1]),simulation_car_stats(db,settings[i-1]).peak_power,static_cast<std::uint16_t>(i*3)};
    for(unsigned i=1;i<6;++i)entries[i].entrant.grid_slot=5-i;
    for(bool controller:{false,true}){
    SDL_JoystickID device=0;if(controller){
        SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
        desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Pit entries controller";
        device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach entry controller");platform.poll();joystick=SDL_OpenJoystick(device);check(joystick!=nullptr,"Open entry controller");}
    for(bool final:{false,true}){
        PitEntries screen(argv[1],system,entries,final);
        check(!screen.update(0xf0).back,"Directions dismissed entry list");
        for(unsigned bit=0;bit<16;++bit){auto step=screen.update(1u<<bit);bool closes=((1u<<bit)&0xff0f)!=0;
            check(step.back==closes && step.sounds==(closes?std::vector<unsigned>{2}:std::vector<unsigned>{}),"Original entry dismissal mask/sound");}
        PitMenu menu(final,0);for(unsigned i=0;i<3;++i)menu.update(0x40);
        PitScreenOptions options;options.fast=true;options.max_frames=10;options.entries=entries;unsigned child_frames=0;
        options.before_frame=[](unsigned f){if(f==1 || f==6)key(SDL_SCANCODE_X,true);if(f==2 || f==7)key(SDL_SCANCODE_X,false);
            if(f==3)key(SDL_SCANCODE_DOWN,true);if(f==4)key(SDL_SCANCODE_DOWN,false);};
        options.observe_entries=[&](unsigned f,const Image& image){++child_frames;check(f<6 && image.width==320 && image.height==240,"Entry child duration/resolution");
            if(f==5 && !controller)platform.save_frame(std::filesystem::path(argv[2])/(final?"pit-starting-grid.bmp":"pit-entry-list.bmp"));};
        options.observe=[&](unsigned,const PitMenu& state,const Image&){check(state.selected()==3 && state.submenu()==0,"Child input leaked into parent");};
        check(run_pit_screen(platform,argv[1],menu,"Toyota Supra RZ","High Speed Ring",options).status==PitScreenStatus::FrameLimit && child_frames==5,"Entry child return/held confirm");
    }
    if(controller){SDL_CloseJoystick(joystick);joystick=nullptr;check(SDL_DetachVirtualJoystick(device),"Detach entry controller");platform.poll();}
    }
    entries[0].entrant.grid_slot=entries[1].entrant.grid_slot;bool rejected=false;try{PitEntries invalid(argv[1],system,entries,true);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid grid accepted");
    std::cout<<"PASS: original pit entry/grid rows with six configured cars, points and dyno stats; dismissal mask, child-screen return and held-confirm isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
