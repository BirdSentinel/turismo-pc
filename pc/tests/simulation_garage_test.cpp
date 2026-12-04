#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "simulation_list.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");Platform platform;CarDatabase db{std::filesystem::path(argv[1])};Bytes state(46048);SimulationState game(state);game.enter();
    for(unsigned i=1;i<=20;++i)game.buy_car(db,i,i%16,100);
    auto before=state;unsigned confirmed=0;SimulationScreenOptions options;options.initial_page="garage.htm";options.game=&game;options.fast=true;options.max_frames=48;
    options.garage_car=[&](unsigned selected){check(selected==18,"Wrong garage row confirmed");++confirmed;};
    options.before_frame=[](unsigned f){if(f>=2 && f<=41)key(SDL_SCANCODE_DOWN,f%2==0);
        if(f==42 || f==43)key(SDL_SCANCODE_UP,f==42);if(f==44 || f==45)key(SDL_SCANCODE_X,f==44);if(f==46 || f==47)key(SDL_SCANCODE_V,f==46);};
    options.observe_garage=[&](unsigned f,const SimulationList& list){
        if(f==1)check(list.active() && list.selected()==0,"Garage automatic focus/current selection");
        if(f==40){check(list.selected()==19,"Garage end boundary");check(list.row_y(19)>=list.box().y && list.row_y(19)+30<=list.box().y+list.box().h,"Selected row clipped");}
        if(f==44)check(!list.active(),"Confirm retained list focus");
    };
    std::filesystem::create_directories(argv[2]);options.observe=[&](unsigned f,std::string_view page,const SimulationNavigation&,const Image&){
        if(f==40)platform.save_frame(std::filesystem::path(argv[2])/"garage-scroll.bmp");if(f==46)check(page=="home.htm","Garage cancel back link");};
    check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && confirmed==1,"Garage list lifecycle");
    check(state==before,"Browsing garage changed saved selected car or settings");
    Bytes empty(46048);SimulationState empty_game(empty);empty_game.enter();options.game=&empty_game;options.max_frames=2;options.before_frame={};options.garage_car={};
    options.observe_garage=[](unsigned,const SimulationList& list){check(!list.active(),"Empty garage got input focus");};
    options.observe=[&](unsigned f,std::string_view page,const SimulationNavigation&,const Image& image){check(page=="garage.htm","Empty garage page");if(f==1){unsigned white=0;for(int y=245;y<290;++y)for(int x=300;x<400;++x)if((image.pixels[y*640+x]&0xffffff)==0xffffff)++white;check(white>30,"Original empty garage message missing");platform.save_frame(std::filesystem::path(argv[2])/"garage-empty.bmp");}};
    check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit,"Empty garage lifecycle");
    std::cout<<"PASS: 20-car SDL garage, scrolling/bounds, selected row visible, confirm/back, immutable saved car selection and original empty list label\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
