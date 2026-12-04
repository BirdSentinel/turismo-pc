#include "simulation_resources.hpp"
#include "platform.hpp"
#include <set>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");SimulationResources resources(argv[1]);check(resources.names().size()==1043,"US page count");
    unsigned areas=0;std::set<std::string> backgrounds;for(auto& name:resources.names()){try{auto page=resources.page(name);areas+=page.areas.size();if(!page.background.empty())backgrounds.insert(page.background);}catch(const std::exception& e){throw std::runtime_error(name+": "+e.what());}}
    auto home=resources.page("HOME.HTM");check(home.background=="HOME.slt" && home.back=="MAP.HTM","Home background/back link");
    check(home.areas.at(0).target=="GARAGE.HTM" && home.areas[0].coordinates==std::array<std::int16_t,4>{113,251,213,351},"Original garage navigation rectangle");
    auto garage=resources.page("garage.htm");check(garage.areas[0].target=="LIST_GARAGE" && garage.back=="HOME.HTM","Garage widget/back link");
    auto bytes=resources.page_bytes("map.htm");for(std::size_t size=0;size<bytes.size();++size){bool rejected=false;try{parse_simulation_page(std::span(bytes).first(size));}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Truncated page accepted");}
    bool rejected=false;try{resources.page("missing.htm");}catch(const std::out_of_range&){rejected=true;}check(rejected,"Unknown page accepted");
    Platform platform;std::filesystem::create_directories(argv[2]);unsigned decoded=0;
    unsigned missing=0;for(auto& background:backgrounds){if(background.ends_with(".slt")){
        if(!resources.has_image(background)){std::cout<<"Unresolved original background: "<<background<<'\n';++missing;continue;}
        auto image=resources.background(background);check(image.width==640 && image.height==480,"Native Simulation background dimensions");++decoded;
        if(background=="HOME.slt" || background=="MAP.slt" || background=="GARAGE.slt"){platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/(background+".bmp"));}}}
    check(decoded>500,"Too few original backgrounds decoded");
    std::cout<<"Decoded "<<decoded<<" original 640x480 SLT backgrounds; "<<missing<<" original references absent from image catalog (not resolved)\n";
    std::cout<<"PASS: 1043 original Simulation pages, "<<areas<<" link/widget regions, case-insensitive lookup, home/garage navigation and truncation checks\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
