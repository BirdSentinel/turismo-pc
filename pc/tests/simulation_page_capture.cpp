// Developer tool: renders Simulation (GT mode) menu pages with a populated
// save and writes one BMP per page, for visual checks of page overlays.
// Usage: turismo-simulation-page-capture DATA OUTPUT_DIR [page.htm ...]
// Without page names every page that has a background image is captured.
#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "system_data.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
int main(int argc,char** argv){try{
    if(argc<3)throw std::runtime_error("Usage: turismo-simulation-page-capture DATA OUTPUT_DIR [page.htm ...]");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    std::filesystem::path data=argv[1],output=argv[2];std::filesystem::create_directories(output);
    SimulationResources resources(data);SystemData system(data);CarDatabase database(data);
    std::vector<std::string> pages;
    for(int i=3;i<argc;++i)pages.push_back(argv[i]);
    if(pages.empty())for(auto& name:resources.names())if(resources.has_image(resources.page(name).background))pages.push_back(name);
    Bytes state(46048);SimulationState game(state);game.enter();
    game.grant_prize_car(system,database,system.car_codes.front(),1);game.select_car(0,&database);
    // Mixed license medals with stored times; B and A licenses acquired.
    const std::uint8_t ranks[24]={3,2,1,3,3,2,3,1, 1,2,3,0,2,1,3,1, 0,0,1,2,0,0,0,0};
    for(unsigned i=0;i<24;++i){state[license_ranks_offset+i]=ranks[i];
        if(ranks[i]){unsigned at=license_records_offset+i*224+(3-ranks[i])*28+12,time=31234+i*4567;for(unsigned b=0;b<4;++b)state[at+b]=std::uint8_t(time>>(8*b));}}
    // Cup results: wins, podiums and a numeric placing.
    const std::uint8_t cups[22]={1,2,3,4,1,2,3,1,5,2,0,0,0,0,0,3,1,2,6,1,2,3};
    for(unsigned i=0;i<22;++i)state[16556+i]=cups[i];
    Platform platform;unsigned saved=0;
    for(auto& page:pages){
        SimulationScreenOptions options;options.initial_page=page;options.game=&game;options.fast=true;options.max_frames=20;
        options.observe=[&](unsigned frame,std::string_view,const SimulationNavigation&,const Image&){
            if(frame==20){auto name=page;for(auto& c:name)if(c=='/' || c=='\\')c='_';platform.save_frame(output/(name+".bmp"));++saved;}};
        try{run_simulation_screen(platform,data,options);}
        catch(const std::exception& e){std::cerr<<page<<": "<<e.what()<<'\n';}
    }
    std::cout<<"Captured "<<saved<<" of "<<pages.size()<<" Simulation pages\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
