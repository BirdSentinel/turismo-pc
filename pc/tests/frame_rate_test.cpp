// Unlocked frame rate: interpolation helpers, then the same race run twice,
// locked (fast) and unlocked with the game's real pacing. The unlocked run
// must draw more pictures than it runs ticks, take the original wall time
// (nothing speeds up) and end in exactly the same game state.
#include "race.hpp"
#include "render_settings.hpp"
#include "frame_interpolation.hpp"
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const std::string& why){if(!good)throw std::runtime_error(why);}
static void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection failed");}
static void helpers(){
    const FixedMatrix yaw90=rotation_yxz(1024,0,0);
    check(interpolate_rotation(identity_rotation,yaw90,0.0)==identity_rotation,"rotation t=0");
    check(interpolate_rotation(identity_rotation,yaw90,1.0)==yaw90,"rotation t=1");
    auto half=interpolate_rotation(identity_rotation,yaw90,0.5),expected=rotation_yxz(512,0,0);
    for(unsigned i=0;i<9;++i)check(std::abs(half[i]-expected[i])<=2,"rotation midpoint");
    check(std::abs(rotation_difference(identity_rotation,yaw90)-std::acos(-1.0)/2)<0.01,"rotation difference");
    check(interpolate_position({0,100,-100},{100,300,100},0.25)==LongVector{25,150,-50},"position");
    check(interpolate_angle(4000,96,0.5)==0,"angle wraps forward");
    check(interpolate_angle(96,4000,0.5)==0,"angle wraps backward");
    CourseView a,b;a.position={0,0,0};b.position={4096,0,0};
    auto mid=interpolate_view(a,b,{0,0,1<<16},{4096,0,1<<16},0.5);check(mid.position[0]==2048,"chase camera blends");
    b.position={1<<22,0,0};auto cut=interpolate_view(a,b,{0,0,1<<16},{0,0,1<<16},0.5);check(cut.position==b.position,"camera cut snaps");
    b.position=a.position;b.rotation=rotation_yxz(2048,0,0);check(interpolate_view(a,b,{},{},0.5).rotation==b.rotation,"view turn snaps");
    b.rotation=a.rotation;b.focal=a.focal*2;check(interpolate_view(a,b,{},{},0.5).focal==b.focal,"zoom jump snaps");
    FrameRateMode mode;check(parse_frame_rate_mode("unlocked",mode) && mode==FrameRateMode::Unlocked && parse_frame_rate_mode("locked",mode) && mode==FrameRateMode::Locked,"framerate parsing");
    check(frame_rate_mode()==FrameRateMode::Locked,"locked frame rate must be the default");
}
struct Run {unsigned ticks=0,draws=0,audio_frames=0;double seconds=0;std::array<CarSlot,6> cars{};unsigned count=0;};
static Run race(Platform& platform,const std::filesystem::path& data,const RaceRequest& request,bool unlocked,unsigned frames){
    set_frame_rate_mode(unlocked?FrameRateMode::Unlocked:FrameRateMode::Locked);
    Run run;RaceOptions options;options.fast=!unlocked;options.max_frames=frames;options.opponent_seed=0x12345678;
    options.before_frame=[&](unsigned frame){++run.ticks;check(frame==run.ticks,"tick numbering");
        if(frame==280)key(SDL_SCANCODE_X,true);
        if(frame==frames-1)key(SDL_SCANCODE_X,false);};
    // TURISMO_FRAME_RATE_CAPTURE=<dir> saves every picture drawn for ticks
    // 330..332 of the unlocked run, to review the in-between frames.
    const char* capture=unlocked?std::getenv("TURISMO_FRAME_RATE_CAPTURE"):nullptr;
    options.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){++run.draws;
        if(capture && frame>=330 && frame<=332){std::filesystem::create_directories(capture);platform.save_frame(std::filesystem::path(capture)/("draw-"+std::to_string(run.draws)+"-tick-"+std::to_string(frame)+".bmp"));}run.count=unsigned(cars.size());std::copy(cars.begin(),cars.end(),run.cars.begin());};
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){run.audio_frames+=unsigned(pcm.size()/2);};
    auto start=SDL_GetTicksNS();run_race(platform,data,request,options);run.seconds=double(SDL_GetTicksNS()-start)/1e9;
    set_frame_rate_mode(FrameRateMode::Locked);return run;
}
int main(int argc,char** argv){try{
    check(argc==2,"Usage: turismo-frame-rate-test DATA");
    helpers();
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    SystemData system(argv[1]);auto request=resolve_race(system,{});Platform platform;
    // 9 s countdown at 30 Hz (270 ticks), then 3 s of racing.
    constexpr unsigned frames=360;
    auto locked=race(platform,argv[1],request,false,frames);
    auto unlocked=race(platform,argv[1],request,true,frames);
    std::cout<<"locked: "<<locked.ticks<<" ticks, "<<locked.draws<<" frames\n"
             <<"unlocked: "<<unlocked.ticks<<" ticks, "<<unlocked.draws<<" frames in "<<unlocked.seconds<<" s ("
             <<unlocked.draws/unlocked.seconds<<" fps, game "<<unlocked.ticks/unlocked.seconds<<" ticks/s)\n";
    check(locked.ticks==frames && unlocked.ticks==frames,"tick count");
    check(locked.audio_frames==unlocked.audio_frames,"audio is generated per tick");
    // Real time: 360 ticks at 30 Hz = 12 s. Nothing may run faster.
    check(unlocked.seconds>frames/30.0*0.97,"unlocked race runs faster than the original");
    check(unlocked.seconds<frames/30.0*1.15,"unlocked race runs slower than the original");
    check(unlocked.draws>unlocked.ticks,"unlocked race draws no extra frames");
    check(locked.count==unlocked.count,"car count");
    for(unsigned i=0;i<locked.count;++i)check(std::memcmp(&locked.cars[i].phys,&unlocked.cars[i].phys,sizeof(CarPhys))==0,"car "+std::to_string(i)+" differs between locked and unlocked");
    check(locked.cars[0].phys.speedometer>0,"player car did not move");
    std::cout<<"Frame rate test passed\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
