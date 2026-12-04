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
        if(key=="geometry"){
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
        }else throw std::runtime_error(where()+"unknown setting '"+key+"'");
    }
}
void save_render_settings() noexcept {
    if(settings_path.empty())return;
    try{
        std::ofstream file(settings_path,std::ios::trunc);
        file<<"# Turismo graphics settings (written by the game; F9/F10/F11 toggle in game).\n"
              "# geometry = ps1      original integer vertices (PS1 wobble, affine textures)\n"
              "# geometry = fixed    sub-pixel vertices, perspective-correct textures\n"
              "# resolution = ps1    races render the original 320x240 frame\n"
              "# resolution = native races render at the window's pixel height\n"
              "# resolution = 720    races render 720 lines, scaled to the window\n"
              "# aspect = 4:3        original picture, pillarboxed\n"
              "# aspect = wide       races fill the window (wider view, Hor+); menus stay 4:3\n"
              "geometry = "<<geometry_mode_name(geometry_mode())<<"\n"
              "resolution = "<<race_resolution_name(race_resolution())<<"\n"
              "aspect = "<<aspect_mode_name(aspect_mode())<<"\n";
    }catch(...){}
}
}
