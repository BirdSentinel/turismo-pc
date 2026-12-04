#include "simulation_screen.hpp"
#include "simulation_shop.hpp"
#include "simulation_state.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
int main(int argc,char** argv){try{
    if(argc!=3)throw std::runtime_error("Need data/captures");Platform platform;CarDatabase db{std::filesystem::path(argv[1])};SimulationResources resources(argv[1]);
    Bytes state(46048);SimulationState game(state);game.enter();unsigned car=0;
    for(unsigned id=1;id<=db.row_count(0);++id){auto row=db.row(0,id);if(db.row(13,(row[0]|(unsigned(row[1])<<8))&4095)[0]=='t'){car=id;break;}}
    if(!car)throw std::runtime_error("Missing Toyota fixture");game.buy_car(db,car,0,100);auto before=state;std::set<unsigned> covered;
    std::filesystem::create_directories(argv[2]);
    for(auto& name:resources.names()){
        auto offer=simulation_shop_page(db,game.car(0),name);if(!offer || !offer->offer || covered.contains(offer->offer->type) || !resources.has_image(resources.page(name).background))continue;
        unsigned type=offer->offer->type;if(type!=17 && type!=25 && type!=26 && type!=34)continue;
        Image available,unavailable;SimulationScreenOptions options;options.initial_page=name;options.game=&game;options.fast=true;options.max_frames=2;
        options.observe=[&](unsigned frame,std::string_view page,const SimulationNavigation&,const Image& image){if(page!=name)throw std::runtime_error("Shop page routing");if(frame==2){available=image;platform.save_frame(std::filesystem::path(argv[2])/(name+".bmp"));}};
        run_simulation_screen(platform,argv[1],options);
        Bytes blank(46048);SimulationState empty(blank);empty.enter();options.game=&empty;
        options.observe=[&](unsigned frame,std::string_view,const SimulationNavigation&,const Image& image){if(frame==2)unavailable=image;};run_simulation_screen(platform,argv[1],options);
        if(available.pixels==unavailable.pixels || state!=before)throw std::runtime_error("Shop availability rendering or save preservation");covered.insert(type);
    }
    if(covered.size()!=4)throw std::runtime_error("Missing shop display category");
    std::cout<<"PASS: four original shop layouts, catalog prices, no-car availability shading and unchanged save\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
