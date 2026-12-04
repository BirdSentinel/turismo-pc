// Renders the same deterministic race twice, once per geometry mode, and
// saves matching frames (ps1-N.bmp / fixed-N.bmp) for visual comparison.
// Also checks that the default mode is PS1 and that both modes differ only
// slightly (same primitives, different sub-pixel placement).
#include "race.hpp"
#include "render_settings.hpp"
#include <iostream>
#include <map>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
static void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection failed");}
int main(int argc,char** argv){try{
    check(argc==3,"Usage: turismo-geometry-mode-capture DATA OUTDIR");
    check(geometry_mode()==GeometryMode::Ps1,"PS1 geometry must be the default");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    std::filesystem::path out=argv[2];std::filesystem::create_directories(out);
    SystemData system(argv[1]);auto request=resolve_race(system,{});Platform platform;
    const unsigned frames[]={240u,330u,420u,480u};
    std::map<unsigned,Image> ps1;
    double total_diff=0;unsigned compared=0;
    for(auto mode:{GeometryMode::Ps1,GeometryMode::Fixed}){
        set_geometry_mode(mode);
        RaceOptions options;options.fast=true;options.max_frames=490;options.opponent_seed=0x12345678;
        options.before_frame=[](unsigned frame){
            if(frame==270)key(SDL_SCANCODE_X,true); // accelerate after the countdown
            if(frame==489)key(SDL_SCANCODE_X,false);
        };
        options.observe=[&](unsigned frame,const CarSlot&,const Image& image){
            for(auto at:frames)if(frame==at){
                platform.present(image);
                platform.save_frame(out/(std::string(geometry_mode_name(mode))+"-"+std::to_string(frame)+".bmp"));
                if(mode==GeometryMode::Ps1)ps1[frame]=image;
                else if(auto it=ps1.find(frame);it!=ps1.end() && it->second.pixels.size()==image.pixels.size()){
                    std::size_t changed=0;
                    for(std::size_t i=0;i<image.pixels.size();++i)changed+=image.pixels[i]!=it->second.pixels[i];
                    double ratio=double(changed)/double(image.pixels.size());
                    std::cout<<"frame "<<frame<<": "<<ratio*100<<"% pixels differ\n";
                    total_diff+=ratio;++compared;
                }
            }
        };
        run_race(platform,argv[1],request,options);
    }
    set_geometry_mode(GeometryMode::Ps1);
    check(compared==std::size(frames),"Missing comparison frames");
    // Same scene, so most of the picture must agree; but fixed mode must
    // actually change the 3D geometry.
    check(total_diff>0,"Fixed geometry produced identical frames");
    check(total_diff/compared<0.6,"Fixed geometry diverges too much from PS1 geometry");
    std::cout<<"Saved geometry comparison frames to "<<out.string()<<'\n';
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
