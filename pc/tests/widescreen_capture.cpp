// Renders the same deterministic race in the original 320x240 frame and in
// the PC native-resolution / widescreen layouts, saving frames for visual
// review (<layout>-<frame>.bmp). Checks output sizes, that the original path
// stays the default, and that Hor+ fills the new side columns with 3D.
#include "race.hpp"
#include "render_settings.hpp"
#include <iostream>
#include <tuple>
#include <stdexcept>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <thread>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif
using namespace turismo;
// Process CPU time (all threads), to catch busy work that wall time hides.
static double cpu_seconds(){
#ifdef _WIN32
    FILETIME created,exited,kernel,user;
    if(!GetProcessTimes(GetCurrentProcess(),&created,&exited,&kernel,&user))return 0;
    auto value=[](FILETIME t){return double((std::uint64_t(t.dwHighDateTime)<<32)|t.dwLowDateTime)*1e-7;};
    return value(kernel)+value(user);
#else
    return 0;
#endif
}
static void check(bool good,const std::string& why){if(!good)throw std::runtime_error(why);}
static void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection failed");}
static void resize(Platform& platform,int width,int height){
    int count=0;auto windows=SDL_GetWindows(&count);check(windows && count>0,"No window");
    SDL_SetWindowSize(windows[0],width,height);SDL_SyncWindow(windows[0]);SDL_free(windows);
    platform.poll();
}
// Fraction of a column band that is not one flat colour (3D content).
static double detail(const Image& image,int x0,int x1){
    std::size_t varied=0,total=0;
    for(int y=0;y<image.height;++y)for(int x=x0+1;x<x1;++x,++total)
        varied+=image.pixels[std::size_t(y)*image.width+x]!=image.pixels[std::size_t(y)*image.width+x-1];
    return total?double(varied)/total:0;
}
int main(int argc,char** argv){try{
    check(argc==3,"Usage: turismo-widescreen-capture DATA OUTDIR");
    check(race_resolution()==240 && aspect_mode()==AspectMode::Original,"The original 320x240 4:3 race frame must be the default");
    {   auto layout=race_frame_layout(1920,1080);check(!layout.target && layout.width==320 && layout.height==240,"Default layout must be the PS1 path");
        set_race_resolution(0);set_aspect_mode(AspectMode::Wide);layout=race_frame_layout(1920,1080);
        check(layout.target && layout.height==1080 && layout.logical_width==426 && layout.extension==53,"16:9 native layout");
        check(layout.width==1920,"16:9 native layout fills the window");
        layout=race_frame_layout(2560,1080);check(layout.logical_width==568 && layout.width==2560,"21:9 native layout");
        layout=race_frame_layout(800,1000);check(layout.logical_width==320 && layout.logical_height==400 && layout.extension_y==80 && layout.width==800 && layout.height==1000,"Portrait window fills with Vert+");
        layout=race_frame_layout(1080,1920);check(layout.logical_height==569 || layout.logical_height==568,"9:16 phone-shaped window");
        layout=race_frame_layout(300,1000);check(layout.logical_height<=1000,"Extreme portrait stays inside the GPU range");
        set_aspect_mode(AspectMode::Original);layout=race_frame_layout(1920,1080);
        check(layout.target && layout.width==1440 && layout.height==1080 && layout.extension==0,"4:3 native layout");
        set_race_resolution(240);set_aspect_mode(AspectMode::Wide);layout=race_frame_layout(1920,1080);
        check(layout.target && layout.width==427 && layout.logical_width==426 && layout.height==240,"Low-resolution widescreen layout");
        int lines=0;check(parse_race_resolution("720p",lines) && lines==720 && parse_race_resolution("native",lines) && lines==0,"Resolution parsing");
        set_race_resolution(240);set_aspect_mode(AspectMode::Original);}
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    std::filesystem::path out=argv[2];std::filesystem::create_directories(out);
    SystemData system(argv[1]);auto request=resolve_race(system,{});Platform platform;
    struct Case {const char* name;int window_w,window_h,lines;AspectMode aspect;GeometryMode geometry;int expect_w,expect_h;};
    const Case cases[]={
        {"ps1",640,480,240,AspectMode::Original,GeometryMode::Ps1,320,240},
        {"native-4x3",1280,720,0,AspectMode::Original,GeometryMode::Ps1,960,720},
        {"native-16x9",1280,720,0,AspectMode::Wide,GeometryMode::Ps1,1280,720},
        {"native-16x9-fixed",1280,720,0,AspectMode::Wide,GeometryMode::Fixed,1280,720},
        {"native-21x9-fixed",1680,720,0,AspectMode::Wide,GeometryMode::Fixed,1680,720},
        {"native-1080p-fixed",1920,1080,0,AspectMode::Wide,GeometryMode::Fixed,1920,1080},
        {"native-portrait-fixed",640,1000,0,AspectMode::Wide,GeometryMode::Fixed,640,1000},
    };
    const unsigned frames[]={200u,330u,450u};
    // TURISMO_WIDESCREEN_CASE=<name> runs one layout only (quick benchmarking).
    const char* only=std::getenv("TURISMO_WIDESCREEN_CASE");
    // TURISMO_DRAW_DISTANCE=1..8 fixes the draw-distance factor (default auto).
    if(const char* factor=std::getenv("TURISMO_DRAW_DISTANCE"))set_draw_distance_setting(std::atoi(factor));
    check(race_draw_distance(1080)==1,"PS1 resolution must keep the original draw distance");
    for(const auto& c:cases){
        if(only && std::string(only)!=c.name)continue;
        resize(platform,c.window_w,c.window_h);
        int ow,oh;std::tie(ow,oh)=platform.output_size();
        set_race_resolution(c.lines);set_aspect_mode(c.aspect);set_geometry_mode(c.geometry);
        auto expected=race_frame_layout(ow,oh);
        // TURISMO_REAL_PACING=1 keeps the game's own 60 Hz pacing, so the CPU
        // share printed below matches what Task Manager shows while playing.
        RaceOptions options;options.fast=!std::getenv("TURISMO_REAL_PACING");options.max_frames=460;options.opponent_seed=0x12345678;
        options.before_frame=[](unsigned frame){
            if(frame==270)key(SDL_SCANCODE_X,true);
            if(frame==459)key(SDL_SCANCODE_X,false);
        };
        unsigned saved=0;
        options.observe=[&](unsigned frame,const CarSlot&,const Image& image){
            for(auto at:frames)if(frame==at){
                // The desktop may clamp or move the window (e.g. a portrait monitor);
                // judge against the size the race actually saw.
                std::tie(ow,oh)=platform.output_size();expected=race_frame_layout(ow,oh);
                check(image.width==expected.width && image.height==expected.height,std::string(c.name)+": frame size "+std::to_string(image.width)+"x"+std::to_string(image.height));
                if(ow==c.window_w && oh==c.window_h)check(image.width==c.expect_w && image.height==c.expect_h,std::string(c.name)+": unexpected layout for the window");
                platform.save_frame(out/(std::string(c.name)+"-"+std::to_string(frame)+".bmp"));++saved;
                if(expected.extension_y){
                    // The added rows show sky above and road below, not black bars.
                    int band=int(expected.extension_y*double(image.height)/expected.logical_height);
                    auto rows=[&](int y0,int y1){std::size_t lit=0,total=0;
                        for(int y=y0;y<y1;++y)for(int x=0;x<image.width;++x,++total)lit+=(image.pixels[std::size_t(y)*image.width+x]&0xffffff)!=0;
                        return total?double(lit)/total:0;};
                    double top=rows(0,band),bottom=rows(image.height-band,image.height);
                    std::cout<<c.name<<" frame "<<frame<<": top/bottom coverage "<<top<<" / "<<bottom<<"\n";
                    check(top>0.9 && bottom>0.9,std::string(c.name)+": portrait rows are empty");
                }
                if(expected.extension){
                    // The added columns show the course, not bars or a stretched sky only.
                    int band=int(expected.extension*double(image.width)/expected.logical_width);
                    double left=detail(image,0,band),right=detail(image,image.width-band,image.width);
                    std::cout<<c.name<<" frame "<<frame<<": side detail "<<left<<" / "<<right<<'\n';
                    check(left>0.01 && right>0.01,std::string(c.name)+": widescreen side columns are empty");
                }
            }
        };
        auto start=SDL_GetTicksNS();auto cpu_start=cpu_seconds();run_race(platform,argv[1],request,options);
        const double wall=double(SDL_GetTicksNS()-start)/1e9,cpu=cpu_seconds()-cpu_start;
        std::cout<<c.name<<": "<<wall*1e3/options.max_frames<<" ms/frame, CPU "<<cpu*1e3/options.max_frames<<" ms/frame ("
                 <<100.0*cpu/wall/std::max(1u,std::thread::hardware_concurrency())<<"% of all cores) at "<<expected.width<<"x"<<expected.height<<"\n";
        check(saved==std::size(frames),std::string(c.name)+": missing frames");
    }
    set_race_resolution(240);set_aspect_mode(AspectMode::Original);set_geometry_mode(GeometryMode::Ps1);
    std::cout<<"Saved widescreen frames to "<<out.string()<<'\n';
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
