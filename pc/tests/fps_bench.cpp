// Unlocked frame-rate benchmark (PC extension, manual tool, not a ctest).
// Runs the default race in a real window with the Vulkan renderer (unless
// renderer=software is given), native resolution, wide aspect, unlocked
// frame rate and vsync off, then prints frames per second and the CPU time
// of each drawing section (frame_profile.hpp).
//   turismo-fps-bench DATA [ticks=450] [width=1920] [height=1080] [geometry=fixed|ps1]
//                     [draw_distance=0] [renderer=vulkan|software]
// Ticks 0..269 are the countdown; the player accelerates from tick 270.
#include "race.hpp"
#include "render_settings.hpp"
#include "frame_profile.hpp"
#include "sampling_profiler.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif
using namespace turismo;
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
int main(int argc,char** argv){try{
    check(argc>=2,"Usage: turismo-fps-bench DATA [ticks] [width] [height] [fixed|ps1] [draw_distance] [vulkan|software]");
    const unsigned ticks=argc>2?unsigned(std::atoi(argv[2])):450u;
    const int width=argc>3?std::atoi(argv[3]):1920,height=argc>4?std::atoi(argv[4]):1080;
    GeometryMode geometry=GeometryMode::Fixed;if(argc>5)check(parse_geometry_mode(argv[5],geometry),"geometry");
    if(argc>6)set_draw_distance_setting(std::atoi(argv[6]));
    RendererKind renderer=RendererKind::Vulkan;if(argc>7)check(parse_renderer_kind(argv[7],renderer),"renderer");
    set_renderer_kind(renderer);
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    SystemData system(argv[1]);auto request=resolve_race(system,{});Platform platform;
    {int count=0;auto windows=SDL_GetWindows(&count);check(windows && count>0,"No window");
     SDL_SetWindowSize(windows[0],width,height);SDL_SyncWindow(windows[0]);SDL_free(windows);platform.poll();}
    set_race_resolution(0);set_aspect_mode(AspectMode::Wide);set_geometry_mode(geometry);
    set_frame_rate_mode(FrameRateMode::Unlocked);set_vsync_enabled(false);set_frame_rate_limit(0);
    const auto [ow,oh]=platform.output_size();
#ifdef _WIN32
    SamplingProfiler sampler;
#endif
    RaceOptions options;options.fast=false;options.max_frames=ticks;options.opponent_seed=0x12345678;
    options.before_frame=[&](unsigned frame){
        if(frame==270)key(SDL_SCANCODE_X,true);
        if(frame==ticks-1)key(SDL_SCANCODE_X,false);
        // Profile the racing part only (the countdown view is a still grid).
        if(frame==270){frame_profile().reset();frame_profile_enable(true);
#ifdef _WIN32
            if(std::getenv("TURISMO_SAMPLE"))sampler.start();
#endif
        }
    };
    unsigned draws=0,racing_draws=0;std::uint64_t racing_start=0;double cpu_start=0;
    options.observe_cars=[&](unsigned frame,std::span<const CarSlot>){++draws;
        if(frame>=270){if(!racing_draws){racing_start=SDL_GetTicksNS();cpu_start=cpu_seconds();}++racing_draws;}};
    auto start=SDL_GetTicksNS();run_race(platform,argv[1],request,options);
    const auto end=SDL_GetTicksNS();
#ifdef _WIN32
    sampler.stop();
#endif
    const double seconds=double(end-start)/1e9,racing=double(end-racing_start)/1e9,cpu=cpu_seconds()-cpu_start;
    frame_profile_enable(false);
    std::printf("%s %dx%d (%s geometry, draw distance %d): %u frames in %.2f s = %.1f fps overall\n",
        renderer_kind_name(renderer),ow,oh,geometry_mode_name(geometry),race_draw_distance(oh),draws,seconds,draws/seconds);
    std::printf("racing: %u frames in %.2f s = %.1f fps (%.3f ms/frame), process CPU %.3f ms/frame (%.1f%% of all cores)\n",
        racing_draws,racing,racing_draws/racing,racing*1e3/std::max(1u,racing_draws),cpu*1e3/std::max(1u,racing_draws),
        100.0*cpu/racing/std::max(1u,std::thread::hardware_concurrency()));
    auto& p=frame_profile();
    for(unsigned i=0;i<unsigned(ProfileSection::Count);++i){
        const auto calls=p.calls[i].load();if(!calls)continue;
        std::printf("  %-16s %8.3f ms/frame  (%llu calls)\n",profile_section_name(ProfileSection(i)),double(p.ns[i].load())/1e6/std::max(1u,racing_draws),(unsigned long long)calls);
    }
#ifdef _WIN32
    if(std::getenv("TURISMO_SAMPLE"))sampler.report(60);
#endif
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
