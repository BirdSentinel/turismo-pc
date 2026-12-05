// Two-player split screen in the PC layouts: checks split_frame_layout and
// renders a deterministic battle race in each layout (original PS1 frame,
// native resolution, widescreen, horizontal and vertical split), saving
// frames for visual review (<case>-<frame>.bmp) and checking that both
// viewports and the added Hor+/Vert+ areas show the course.
#include "battle_runner.hpp"
#include "render_settings.hpp"
#include <iostream>
#include <stdexcept>
#include <tuple>
using namespace turismo;
static void check(bool good,const std::string& why){if(!good)throw std::runtime_error(why);}
static void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection failed");}
static void resize(Platform& platform,int width,int height){
    int count=0;auto windows=SDL_GetWindows(&count);check(windows && count>0,"No window");
    SDL_SetWindowSize(windows[0],width,height);SDL_SyncWindow(windows[0]);SDL_free(windows);
    platform.poll();
}
// Fraction of neighbouring pixel pairs that differ inside a rectangle (3D content).
static double detail(const Image& image,int x0,int y0,int x1,int y1){
    std::size_t varied=0,total=0;
    for(int y=y0;y<y1;++y)for(int x=x0+1;x<x1;++x,++total)
        varied+=image.pixels[std::size_t(y)*image.width+x]!=image.pixels[std::size_t(y)*image.width+x-1];
    return total?double(varied)/total:0;
}
int main(int argc,char** argv){try{
    check(argc==3,"Usage: turismo-split-screen-capture DATA OUTDIR");
    check(split_mode()==SplitMode::Horizontal,"Horizontal split must be the default");
    {   auto layout=split_frame_layout(1920,1080);
        check(!layout.target && layout.width==320 && layout.height==240 && layout.logical_height==120,"Default split layout must be the PS1 path");
        set_race_resolution(0);set_aspect_mode(AspectMode::Wide);layout=split_frame_layout(1920,1080);
        check(layout.target && !layout.vertical && layout.width==1920 && layout.height==1080 && layout.viewport_height==540,"16:9 native horizontal split");
        check(layout.logical_width==426 && layout.logical_height==120 && layout.extension==53 && layout.second_y()==540,"16:9 horizontal viewport frame");
        set_split_mode(SplitMode::Vertical);layout=split_frame_layout(1920,1080);
        check(layout.target && layout.vertical && layout.width==1920 && layout.height==1080 && layout.viewport_width==960 && layout.second_x()==960,"16:9 native vertical split");
        check(layout.logical_width==320 && layout.logical_height==360 && layout.extension_y==120 && layout.frame_logical_width==640,"16:9 vertical viewport frame (Vert+)");
        check(layout.equivalent_height()==720,"Vertical split draw-distance height");
        layout=split_frame_layout(1080,1920);check(layout.logical_height<=1000 && layout.width<=1080 && layout.height<=1920,"Portrait vertical split stays in range");
        set_aspect_mode(AspectMode::Original);layout=split_frame_layout(1920,1080);
        check(layout.target && layout.width==1440 && layout.height==1080 && layout.logical_height==480,"4:3 vertical split");
        set_race_resolution(240);layout=split_frame_layout(1920,1080);
        check(layout.target && layout.width==640 && layout.height==480,"PS1-resolution vertical split keeps one pixel per logical unit");
        set_split_mode(SplitMode::Horizontal);layout=split_frame_layout(1920,1080);check(!layout.target,"PS1 4:3 horizontal split is the original path");
        set_aspect_mode(AspectMode::Wide);layout=split_frame_layout(1920,1080);
        check(layout.target && layout.height==240 && layout.viewport_height==120 && layout.logical_width==426,"Low-resolution widescreen split");
        SplitMode parsed;check(parse_split_mode("vertical",parsed) && parsed==SplitMode::Vertical && parse_split_mode("Horizontal",parsed) && parsed==SplitMode::Horizontal,"Split parsing");
        set_aspect_mode(AspectMode::Original);}
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    std::filesystem::path out=argv[2];std::filesystem::create_directories(out);
    Platform platform;
    struct Case {const char* name;int window_w,window_h,lines;AspectMode aspect;SplitMode split;GeometryMode geometry;};
    const Case cases[]={
        {"ps1",640,480,240,AspectMode::Original,SplitMode::Horizontal,GeometryMode::Ps1},
        {"native-4x3-horizontal",1280,720,0,AspectMode::Original,SplitMode::Horizontal,GeometryMode::Ps1},
        {"native-16x9-horizontal",1280,720,0,AspectMode::Wide,SplitMode::Horizontal,GeometryMode::Fixed},
        {"native-16x9-vertical",1280,720,0,AspectMode::Wide,SplitMode::Vertical,GeometryMode::Fixed},
        {"native-4x3-vertical",1280,720,0,AspectMode::Original,SplitMode::Vertical,GeometryMode::Ps1},
        {"ps1-16x9-vertical",1280,720,240,AspectMode::Wide,SplitMode::Vertical,GeometryMode::Ps1},
        {"native-1080p-horizontal",1920,1080,0,AspectMode::Wide,SplitMode::Horizontal,GeometryMode::Fixed},
        {"native-1080p-vertical",1920,1080,0,AspectMode::Wide,SplitMode::Vertical,GeometryMode::Fixed},
    };
    // TURISMO_SPLIT_CASE=<name> runs one layout only.
    const char* only=std::getenv("TURISMO_SPLIT_CASE");
    std::array<ArcadeRaceSelection,2> selections;for(auto& p:selections)p.mode=2;selections[1].maker=1;
    for(const auto& c:cases){
        if(only && std::string(only)!=c.name)continue;
        resize(platform,c.window_w,c.window_h);
        set_race_resolution(c.lines);set_aspect_mode(c.aspect);set_split_mode(c.split);set_geometry_mode(c.geometry);
        BattleOptions options;options.fast=true;options.max_frames=330;options.vibration=false;
        // P1 accelerates (keyboard X), P2 waits on the grid; frame 320 opens the pause menu.
        options.before_frame=[](unsigned frame){
            if(frame==1)key(SDL_SCANCODE_X,true);
            if(frame==318 || frame==319)key(SDL_SCANCODE_RETURN,frame==318);
        };
        unsigned saved=0;
        options.observe=[&](unsigned frame,const BattleRace& race,const Image& image,bool paused){
            if(frame!=200 && frame!=300 && frame!=325)return;
            int ow,oh;std::tie(ow,oh)=platform.output_size();
            const auto expected=split_frame_layout(ow,oh);const auto& layout=race.layout();
            check(layout.target==expected.target && image.width==expected.width && image.height==expected.height,
                std::string(c.name)+": frame size "+std::to_string(image.width)+"x"+std::to_string(image.height));
            platform.save_frame(out/(std::string(c.name)+"-"+std::to_string(frame)+".bmp"));++saved;
            check(race.requests()[0].course_id==race.requests()[0].menu_course_id,std::string(c.name)+": two-player races must use the full single-player course");
            if(frame==325){check(paused,std::string(c.name)+": pause menu did not open");return;}
            // Both viewports show the course; the added columns/rows too.
            const int vw=layout.target?layout.viewport_width:320,vh=layout.target?layout.viewport_height:120;
            const int sx=layout.target?layout.second_x():0,sy=layout.target?layout.second_y():120;
            const double first=detail(image,0,0,vw,vh),second=detail(image,sx,sy,sx+vw,sy+vh);
            std::cout<<c.name<<" frame "<<frame<<": viewport detail "<<first<<" / "<<second;
            check(first>0.01 && second>0.01,std::string(c.name)+": a viewport is empty");
            if(layout.extension){
                const int band=int(layout.extension*double(vw)/layout.logical_width);
                const double left=detail(image,0,0,band,vh),right=detail(image,vw-band,0,vw,vh);
                std::cout<<", side detail "<<left<<" / "<<right;
                check(left>0.01 && right>0.01,std::string(c.name)+": Hor+ side columns are empty");
            }
            if(layout.extension_y){
                const int band=int(layout.extension_y*double(vh)/layout.logical_height);
                const double top=detail(image,0,0,vw,band),bottom=detail(image,0,vh-band,vw,vh);
                std::cout<<", top/bottom detail "<<top<<" / "<<bottom;
                check(bottom>0.01,std::string(c.name)+": Vert+ rows below are empty");
            }
            std::cout<<'\n';
        };
        auto action=run_battle_race(platform,argv[1],selections,options);
        key(SDL_SCANCODE_X,false);platform.poll();
        check(action==RaceAction::FrameLimit && saved==3,std::string(c.name)+": race did not reach its frames");
    }
    if(!only){
        // Settings changed mid-race (Pause > Options) apply on the next frame:
        // PS1 horizontal -> native wide vertical -> back to the PS1 frame.
        resize(platform,1280,720);
        set_race_resolution(240);set_aspect_mode(AspectMode::Original);set_split_mode(SplitMode::Horizontal);
        BattleOptions options;options.fast=true;options.max_frames=60;options.vibration=false;
        options.before_frame=[](unsigned frame){
            if(frame==20){set_race_resolution(0);set_aspect_mode(AspectMode::Wide);set_split_mode(SplitMode::Vertical);}
            if(frame==40){set_race_resolution(240);set_aspect_mode(AspectMode::Original);set_split_mode(SplitMode::Horizontal);}
        };
        unsigned checked=0;
        options.observe=[&](unsigned frame,const BattleRace& race,const Image& image,bool){
            const auto& layout=race.layout();
            if(frame==10 || frame==50){check(!layout.target && image.width==320 && image.height==240,"Mid-race switch back to the PS1 split");++checked;}
            if(frame==30){int ow,oh;std::tie(ow,oh)=platform.output_size();
                check(layout.target && layout.vertical && image.width==split_frame_layout(ow,oh).width,"Mid-race switch to the vertical native split");
                platform.save_frame(out/"switch-vertical-30.bmp");++checked;}
        };
        check(run_battle_race(platform,argv[1],selections,options)==RaceAction::FrameLimit && checked==3,"Mid-race settings switch");
    }
    set_race_resolution(240);set_aspect_mode(AspectMode::Original);set_split_mode(SplitMode::Horizontal);set_geometry_mode(GeometryMode::Ps1);
    std::cout<<"split screen captures in "<<out.string()<<'\n';
    return 0;
}catch(const std::exception& error){std::cerr<<error.what()<<'\n';return 1;}}
