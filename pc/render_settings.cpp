#include "render_settings.hpp"
#include <algorithm>
#include <atomic>
#include <cctype>
#include <charconv>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <string>
namespace turismo {
namespace {
std::atomic<GeometryMode> mode{GeometryMode::Ps1};
std::atomic<int> resolution{240};
std::atomic<int> last_enhanced_resolution{0};
std::atomic<AspectMode> aspect{AspectMode::Original};
std::atomic<RendererKind> renderer{RendererKind::Vulkan};
std::atomic<FrameRateMode> frame_rate{FrameRateMode::Locked};
std::atomic<bool> vsync{true};
std::atomic<bool> fullscreen{true};
std::atomic<int> fps_limit{0};
std::atomic<int> draw_distance{0};
std::atomic<SplitMode> split{SplitMode::Horizontal};
std::filesystem::path settings_path;
constexpr int minimum_lines=240,maximum_lines=4320;
std::string trim(std::string text){
    auto begin=text.find_first_not_of(" \t\r\n"),end=text.find_last_not_of(" \t\r\n");
    return begin==std::string::npos?std::string{}:text.substr(begin,end-begin+1);
}
std::string lower(std::string text){for(auto& c:text)c=char(std::tolower(static_cast<unsigned char>(c)));return text;}
}
GeometryMode geometry_mode() noexcept {return mode.load(std::memory_order_relaxed);}
void set_geometry_mode(GeometryMode value) noexcept {mode.store(value,std::memory_order_relaxed);}
GeometryMode toggle_geometry_mode() noexcept {
    auto next=geometry_mode()==GeometryMode::Ps1?GeometryMode::Fixed:GeometryMode::Ps1;
    set_geometry_mode(next);return next;
}
const char* geometry_mode_name(GeometryMode value) noexcept {return value==GeometryMode::Fixed?"fixed":"ps1";}
bool parse_geometry_mode(std::string_view text,GeometryMode& out) noexcept {
    auto value=lower(trim(std::string(text)));
    if(value=="ps1" || value=="original" || value=="psx"){out=GeometryMode::Ps1;return true;}
    if(value=="fixed" || value=="precise" || value=="pgxp"){out=GeometryMode::Fixed;return true;}
    return false;
}
int race_resolution() noexcept {return resolution.load(std::memory_order_relaxed);}
void set_race_resolution(int lines) noexcept {
    if(lines!=0)lines=std::clamp(lines,minimum_lines,maximum_lines);
    resolution.store(lines,std::memory_order_relaxed);
    if(lines!=minimum_lines)last_enhanced_resolution.store(lines,std::memory_order_relaxed);
}
int toggle_race_resolution() noexcept {
    int next=race_resolution()==minimum_lines?last_enhanced_resolution.load(std::memory_order_relaxed):minimum_lines;
    set_race_resolution(next);return next;
}
std::string race_resolution_name(int lines){
    if(lines==0)return "native";
    if(lines==minimum_lines)return "ps1";
    return std::to_string(lines);
}
bool parse_race_resolution(std::string_view text,int& out) noexcept {
    auto value=lower(trim(std::string(text)));
    if(value=="ps1" || value=="original" || value=="psx"){out=minimum_lines;return true;}
    if(value=="native" || value=="window"){out=0;return true;}
    if(!value.empty() && value.back()=='p')value.pop_back(); // "1080p"
    int lines=0;auto [end,error]=std::from_chars(value.data(),value.data()+value.size(),lines);
    if(error!=std::errc{} || end!=value.data()+value.size() || lines<minimum_lines || lines>maximum_lines)return false;
    out=lines;return true;
}
RendererKind renderer_kind() noexcept {return renderer.load(std::memory_order_relaxed);}
void set_renderer_kind(RendererKind value) noexcept {renderer.store(value,std::memory_order_relaxed);}
RendererKind toggle_renderer_kind() noexcept {
    auto next=renderer_kind()==RendererKind::Vulkan?RendererKind::Software:RendererKind::Vulkan;
    set_renderer_kind(next);return next;
}
const char* renderer_kind_name(RendererKind value) noexcept {return value==RendererKind::Software?"software":"vulkan";}
bool parse_renderer_kind(std::string_view text,RendererKind& out) noexcept {
    auto value=lower(trim(std::string(text)));
    if(value=="vulkan" || value=="gpu" || value=="hardware"){out=RendererKind::Vulkan;return true;}
    if(value=="software" || value=="cpu"){out=RendererKind::Software;return true;}
    return false;
}
AspectMode aspect_mode() noexcept {return aspect.load(std::memory_order_relaxed);}
void set_aspect_mode(AspectMode value) noexcept {aspect.store(value,std::memory_order_relaxed);}
AspectMode toggle_aspect_mode() noexcept {
    auto next=aspect_mode()==AspectMode::Original?AspectMode::Wide:AspectMode::Original;
    set_aspect_mode(next);return next;
}
const char* aspect_mode_name(AspectMode value) noexcept {return value==AspectMode::Wide?"wide":"4:3";}
bool parse_aspect_mode(std::string_view text,AspectMode& out) noexcept {
    auto value=lower(trim(std::string(text)));
    if(value=="4:3" || value=="original" || value=="ps1"){out=AspectMode::Original;return true;}
    if(value=="wide" || value=="window" || value=="hor+" || value=="widescreen"){out=AspectMode::Wide;return true;}
    return false;
}
FrameRateMode frame_rate_mode() noexcept {return frame_rate.load(std::memory_order_relaxed);}
void set_frame_rate_mode(FrameRateMode value) noexcept {frame_rate.store(value,std::memory_order_relaxed);}
FrameRateMode toggle_frame_rate_mode() noexcept {
    auto next=frame_rate_mode()==FrameRateMode::Locked?FrameRateMode::Unlocked:FrameRateMode::Locked;
    set_frame_rate_mode(next);return next;
}
const char* frame_rate_mode_name(FrameRateMode value) noexcept {return value==FrameRateMode::Unlocked?"unlocked":"locked";}
bool parse_frame_rate_mode(std::string_view text,FrameRateMode& out) noexcept {
    auto value=lower(trim(std::string(text)));
    if(value=="locked" || value=="original" || value=="ps1"){out=FrameRateMode::Locked;return true;}
    if(value=="unlocked" || value=="high" || value=="interpolated"){out=FrameRateMode::Unlocked;return true;}
    return false;
}
bool vsync_enabled() noexcept {return vsync.load(std::memory_order_relaxed);}
void set_vsync_enabled(bool value) noexcept {vsync.store(value,std::memory_order_relaxed);}
bool toggle_vsync() noexcept {const bool next=!vsync_enabled();set_vsync_enabled(next);return next;}
bool fullscreen_enabled() noexcept {return fullscreen.load(std::memory_order_relaxed);}
void set_fullscreen_enabled(bool value) noexcept {fullscreen.store(value,std::memory_order_relaxed);}
bool render_settings_file_active() noexcept {return !settings_path.empty();}
int draw_distance_setting() noexcept {return draw_distance.load(std::memory_order_relaxed);}
void set_draw_distance_setting(int value) noexcept {draw_distance.store(std::clamp(value,0,8),std::memory_order_relaxed);}
int race_draw_distance(int output_height) noexcept {
    if(race_resolution()==minimum_lines)return 1; // PS1 resolution: original distances
    if(const int fixed=draw_distance_setting())return fixed;
    return std::clamp((output_height+120)/240,2,4);
}
int frame_rate_limit() noexcept {return fps_limit.load(std::memory_order_relaxed);}
void set_frame_rate_limit(int value) noexcept {fps_limit.store(std::clamp(value,0,1000),std::memory_order_relaxed);}
RaceFrameLayout race_frame_layout(int window_width,int window_height) noexcept {
    RaceFrameLayout layout;
    window_width=std::max(window_width,1);window_height=std::max(window_height,1);
    const bool wide=aspect_mode()==AspectMode::Wide;
    const int lines=race_resolution();
    // Hor+ (window wider than 4:3): the 240 visible lines stay, columns are
    // added on both sides. Vert+ (taller than 4:3, portrait): the 320 columns
    // stay, lines are added above and below. The logical frame must stay
    // inside the GPU's signed 11-bit vertex range, so it is capped at 1000.
    const double ratio=double(window_width)/window_height;
    const double frame_aspect=wide?std::clamp(ratio,320.0/1000.0,1000.0/240.0):4.0/3.0;
    if(frame_aspect>=4.0/3.0)layout.extension=std::max(0,int(std::lround((240.0*frame_aspect-320.0)/2.0)));
    else layout.extension_y=std::max(0,int(std::lround((320.0/frame_aspect-240.0)/2.0)));
    layout.logical_width=320+2*layout.extension;
    layout.logical_height=240+2*layout.extension_y;
    // The picture keeps the window's exact shape; the logical frame rounds
    // to whole extra columns/rows, so its two axes differ by < 0.5%.
    layout.display_aspect=layout.extension || layout.extension_y?frame_aspect:4.0/3.0;
    if(lines==minimum_lines && !layout.extension && !layout.extension_y)return layout; // original path
    layout.target=true;
    if(lines==0){
        // The largest frame of this aspect that fits the window.
        if(ratio>layout.display_aspect){layout.height=window_height;layout.width=int(std::lround(window_height*layout.display_aspect));}
        else{layout.width=window_width;layout.height=int(std::lround(window_width/layout.display_aspect));}
    }else{
        // N lines for the original 240-line core; extra rows scale with it.
        const double scale=lines/240.0;
        layout.height=int(std::lround(layout.logical_height*scale));
        layout.width=int(std::lround(layout.height*layout.display_aspect));
    }
    layout.width=std::clamp(layout.width,320,16384);
    layout.height=std::clamp(layout.height,240,16384);    return layout;
}
SplitMode split_mode() noexcept {return split.load(std::memory_order_relaxed);}
void set_split_mode(SplitMode value) noexcept {split.store(value,std::memory_order_relaxed);}
SplitMode toggle_split_mode() noexcept {
    auto next=split_mode()==SplitMode::Horizontal?SplitMode::Vertical:SplitMode::Horizontal;
    set_split_mode(next);return next;
}
const char* split_mode_name(SplitMode value) noexcept {return value==SplitMode::Vertical?"vertical":"horizontal";}
bool parse_split_mode(std::string_view text,SplitMode& out) noexcept {
    auto value=lower(trim(std::string(text)));
    if(value=="horizontal" || value=="top-bottom" || value=="original"){out=SplitMode::Horizontal;return true;}
    if(value=="vertical" || value=="side-by-side" || value=="left-right"){out=SplitMode::Vertical;return true;}
    return false;
}
SplitFrameLayout split_frame_layout(int window_width,int window_height) noexcept {
    SplitFrameLayout layout;
    window_width=std::max(window_width,1);window_height=std::max(window_height,1);
    const bool wide=aspect_mode()==AspectMode::Wide;
    const bool vertical=split_mode()==SplitMode::Vertical;
    const int lines=race_resolution();
    layout.vertical=vertical;
    // Whole picture: the window's shape (wide) or 4:3. Each viewport is half
    // of it; its logical frame grows from the original 320x120 viewport
    // (8:3) by whole columns (Hor+) or rows (Vert+), at most 1000 logical
    // units (signed 11-bit GPU vertex range), like race_frame_layout.
    const double ratio=double(window_width)/window_height;
    const double frame_aspect=wide?ratio:4.0/3.0;
    const double viewport_aspect=std::clamp(vertical?frame_aspect/2.0:frame_aspect*2.0,320.0/1000.0,1000.0/120.0);
    constexpr double core_aspect=320.0/120.0;
    if(viewport_aspect>=core_aspect)layout.extension=std::max(0,int(std::lround((120.0*viewport_aspect-320.0)/2.0)));
    else layout.extension_y=std::max(0,int(std::lround((320.0/viewport_aspect-120.0)/2.0)));
    layout.logical_width=320+2*layout.extension;
    layout.logical_height=120+2*layout.extension_y;
    layout.frame_logical_width=vertical?2*layout.logical_width:layout.logical_width;
    layout.frame_logical_height=vertical?layout.logical_height:2*layout.logical_height;
    // Original path: top/bottom 320x120 viewports in the 320x240 VRAM frame.
    if(!vertical && lines==minimum_lines && !layout.extension && !layout.extension_y)return layout;
    layout.target=true;
    const double shown_aspect=vertical?viewport_aspect*2.0:viewport_aspect/2.0;
    if(lines==0){
        // The largest picture of this shape that fits the window, split in two.
        int width,height;
        if(ratio>shown_aspect){height=window_height;width=int(std::lround(window_height*shown_aspect));}
        else{width=window_width;height=int(std::lround(window_width/shown_aspect));}
        layout.viewport_width=vertical?width/2:width;
        layout.viewport_height=vertical?height:height/2;
    }else{
        // N lines for the original 240-line picture: one logical unit is
        // N/240 pixels, the same density as a single-player race.
        const double scale=lines/240.0;
        layout.viewport_height=int(std::lround(layout.logical_height*scale));
        layout.viewport_width=int(std::lround(layout.viewport_height*viewport_aspect));
    }
    layout.viewport_width=std::clamp(layout.viewport_width,160,8192);
    layout.viewport_height=std::clamp(layout.viewport_height,120,8192);
    layout.width=vertical?2*layout.viewport_width:layout.viewport_width;
    layout.height=vertical?layout.viewport_height:2*layout.viewport_height;
    layout.display_aspect=double(layout.width)/layout.height;
    return layout;
}
void load_render_settings(const std::filesystem::path& path){
    settings_path=path;
    std::ifstream file(path);
    if(!file)return;
    std::string line;unsigned number=0;
    while(std::getline(file,line)){
        ++number;
        if(auto comment=line.find('#');comment!=std::string::npos)line.resize(comment);
        line=trim(line);if(line.empty())continue;
        auto equals=line.find('=');
        auto where=[&]{return path.string()+":"+std::to_string(number)+": ";};
        if(equals==std::string::npos)throw std::runtime_error(where()+"expected key = value");
        auto key=lower(trim(line.substr(0,equals))),value=line.substr(equals+1);
        if(key=="renderer"){
            RendererKind parsed;
            if(!parse_renderer_kind(value,parsed))throw std::runtime_error(where()+"renderer must be vulkan or software");
            set_renderer_kind(parsed);
        }else if(key=="geometry"){
            GeometryMode parsed;
            if(!parse_geometry_mode(value,parsed))throw std::runtime_error(where()+"geometry must be ps1 or fixed");
            set_geometry_mode(parsed);
        }else if(key=="resolution"){
            int parsed;
            if(!parse_race_resolution(value,parsed))throw std::runtime_error(where()+"resolution must be ps1, native or 240..4320 lines");
            set_race_resolution(parsed);
        }else if(key=="aspect"){
            AspectMode parsed;
            if(!parse_aspect_mode(value,parsed))throw std::runtime_error(where()+"aspect must be 4:3 or wide");
            set_aspect_mode(parsed);
        }else if(key=="framerate"){
            FrameRateMode parsed;
            if(!parse_frame_rate_mode(value,parsed))throw std::runtime_error(where()+"framerate must be locked or unlocked");
            set_frame_rate_mode(parsed);
        }else if(key=="vsync"){
            auto text=lower(trim(value));
            if(text=="on" || text=="1" || text=="true" || text=="yes")set_vsync_enabled(true);
            else if(text=="off" || text=="0" || text=="false" || text=="no")set_vsync_enabled(false);
            else throw std::runtime_error(where()+"vsync must be on or off");
        }else if(key=="fullscreen"){
            auto text=lower(trim(value));
            if(text=="on" || text=="1" || text=="true" || text=="yes")set_fullscreen_enabled(true);
            else if(text=="off" || text=="0" || text=="false" || text=="no")set_fullscreen_enabled(false);
            else throw std::runtime_error(where()+"fullscreen must be on or off");
        }else if(key=="fps_limit"){
            auto text=trim(value);int parsed=0;auto [end,error]=std::from_chars(text.data(),text.data()+text.size(),parsed);
            if(error!=std::errc{} || end!=text.data()+text.size() || parsed<0 || parsed>1000)throw std::runtime_error(where()+"fps_limit must be 0..1000");
            set_frame_rate_limit(parsed);
        }else if(key=="draw_distance"){
            auto text=lower(trim(value));int parsed=0;
            if(text!="auto"){
                auto [end,error]=std::from_chars(text.data(),text.data()+text.size(),parsed);
                if(error!=std::errc{} || end!=text.data()+text.size() || parsed<1 || parsed>8)throw std::runtime_error(where()+"draw_distance must be auto or 1..8");
            }
            set_draw_distance_setting(parsed);
        }else if(key=="split"){
            SplitMode parsed;
            if(!parse_split_mode(value,parsed))throw std::runtime_error(where()+"split must be horizontal or vertical");
            set_split_mode(parsed);
        }else throw std::runtime_error(where()+"unknown setting '"+key+"'");
    }
}
void save_render_settings() noexcept {
    if(settings_path.empty())return;
    try{
        if(settings_path.has_parent_path())std::filesystem::create_directories(settings_path.parent_path());
        std::ofstream file(settings_path,std::ios::trunc);
        file<<"# Turismo graphics settings (written by the game; Options > Configuration 3 changes them in game).\n"
              "# renderer = vulkan   everything is drawn on the graphics card (Vulkan)\n"
              "# renderer = software the original CPU renderer\n"
              "# geometry = ps1      original integer vertices (PS1 wobble, affine textures)\n"
              "# geometry = fixed    sub-pixel vertices, perspective-correct textures\n"
              "# resolution = ps1    races render the original 320x240 frame\n"
              "# resolution = native races render at the window's pixel height\n"
              "# resolution = 720    races render 720 lines, scaled to the window\n"
              "# aspect = 4:3        original picture, pillarboxed\n"
              "# aspect = wide       races fill the window (wider view, Hor+); menus stay 4:3\n"
              "# framerate = locked  original pacing, one picture per game tick (30 fps races)\n"
              "# framerate = unlocked races draw at the display rate, interpolated; game speed unchanged\n"
              "# fullscreen = on | off  on: borderless fullscreen at the display resolution (default); off: resizable window\n"
              "# vsync = on | off    wait for the display refresh (off: unlocked races may exceed it)\n"
              "# fps_limit = 0       frame cap for unlocked races (0 = none)\n"
              "# draw_distance = auto  race LOD/draw distance multiplier above PS1 resolution (auto or 1..8)\n"
              "# split = horizontal  two-player split screen: top/bottom (original); vertical = side by side\n"
              "renderer = "<<renderer_kind_name(renderer_kind())<<"\n"
              "geometry = "<<geometry_mode_name(geometry_mode())<<"\n"
              "resolution = "<<race_resolution_name(race_resolution())<<"\n"
              "aspect = "<<aspect_mode_name(aspect_mode())<<"\n"
              "framerate = "<<frame_rate_mode_name(frame_rate_mode())<<"\n"
              "vsync = "<<(vsync_enabled()?"on":"off")<<"\n"
              "fullscreen = "<<(fullscreen_enabled()?"on":"off")<<"\n"
              "fps_limit = "<<frame_rate_limit()<<"\n"
              "draw_distance = "<<(draw_distance_setting()?std::to_string(draw_distance_setting()):std::string("auto"))<<"\n"
              "split = "<<split_mode_name(split_mode())<<"\n";
    }catch(...){}
}
}
