#include "render_settings.hpp"
#include <atomic>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <string>
namespace turismo {
namespace {
std::atomic<GeometryMode> mode{GeometryMode::Ps1};
std::filesystem::path settings_path;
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
        if(equals==std::string::npos)throw std::runtime_error(path.string()+":"+std::to_string(number)+": expected key = value");
        auto key=lower(trim(line.substr(0,equals))),value=line.substr(equals+1);
        if(key=="geometry"){
            GeometryMode parsed;
            if(!parse_geometry_mode(value,parsed))throw std::runtime_error(path.string()+":"+std::to_string(number)+": geometry must be ps1 or fixed");
            set_geometry_mode(parsed);
        }else throw std::runtime_error(path.string()+":"+std::to_string(number)+": unknown setting '"+key+"'");
    }
}
void save_render_settings() noexcept {
    if(settings_path.empty())return;
    try{
        std::ofstream file(settings_path,std::ios::trunc);
        file<<"# Turismo graphics settings. F9 toggles the geometry mode in game.\n"
              "# geometry = ps1    original integer vertices (PS1 wobble, affine textures)\n"
              "# geometry = fixed  sub-pixel vertices, perspective-correct textures\n"
              "geometry = "<<geometry_mode_name(geometry_mode())<<"\n";
    }catch(...){}
}
}
