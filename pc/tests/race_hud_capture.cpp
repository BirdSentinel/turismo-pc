// Captures the single-screen race HUD at the original overlay milestones:
// start caption, countdown digits/START, record blocks and pause blink.
#include "race.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
static void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection failed");}
int main(int argc,char** argv){try{
    check(argc==3,"Usage: turismo-race-hud-capture DATA OUTDIR");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    std::filesystem::path out=argv[2];std::filesystem::create_directories(out);
    SystemData system(argv[1]);auto request=resolve_race(system,{});Platform platform;
    RaceOptions options;options.fast=true;options.max_frames=310;options.opponent_seed=0x12345678;
    options.record_total_ms=83456;options.record_lap_ms=41234;
    unsigned loud_countdown_frames=0;
    options.observe_audio=[&](unsigned frame,std::span<const std::int16_t> pcm){
        // Engines idle quietly on the grid; SFX 8 makes the beep frames loud.
        if(frame>=150 && frame<270){int peak=0;for(auto v:pcm)peak=std::max(peak,std::abs(int(v)));if(peak>2000)++loud_countdown_frames;}
    };
    options.before_frame=[](unsigned frame){
        if(frame==300)key(SDL_SCANCODE_RETURN,true);
        if(frame==301)key(SDL_SCANCODE_RETURN,false);
    };
    options.observe=[&](unsigned frame,const CarSlot&,const Image& image){
        for(unsigned at:{1u,152u,182u,212u,245u,302u,303u,304u,305u})if(frame==at){platform.present(image);platform.save_frame(out/("hud-"+std::to_string(frame)+".bmp"));}
    };
    run_race(platform,argv[1],request,options);
    std::cout<<"Captured race HUD frames to "<<out.string()<<"; loud countdown frames: "<<loud_countdown_frames<<'\n';
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
