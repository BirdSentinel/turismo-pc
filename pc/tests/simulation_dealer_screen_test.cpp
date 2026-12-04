#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "simulation_list.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;SimulationResources resources(argv[1]);CarDatabase database{std::filesystem::path(argv[1])};SystemData system{std::filesystem::path(argv[1])};SimulationDealer dealer(argv[1],database,system);
    Bytes state(46048);SimulationState game(state);game.enter();auto before=state;unsigned pages=0;
    std::filesystem::create_directories(argv[2]);
    for(const auto& name:resources.names()){
        SimulationLayout layout(resources.page(name));unsigned type=0;
        for(const auto& widget:layout.widgets)if(widget.type>=1 && widget.type<=10){type=widget.type;break;}
        if(!type || !resources.has_image(resources.page(name).background))continue;
        bool used=name.find("-used-")!=std::string::npos,special=name.find("-special")!=std::string::npos;
        auto expected=dealer.cars("tnhsamlvdc"[type-1],used?3:special?1:0,game.day());
        SimulationScreenOptions options;options.initial_page=name;options.game=&game;options.fast=true;options.max_frames=6;
        bool saw_list=false,selected=false;
        options.observe_garage=[&](unsigned,const SimulationList& list){saw_list=true;check(list.active()==!expected.empty(),"Dealer list activation");};
        options.before_frame=[&](unsigned frame){if(expected.empty())return;if(frame==2)key(SDL_SCANCODE_DOWN,true);if(frame==3)key(SDL_SCANCODE_DOWN,false);if(frame==4)key(SDL_SCANCODE_X,true);if(frame==5)key(SDL_SCANCODE_X,false);};
        options.dealer_offer=[&](const SimulationCarOffer& offer){auto& row=expected[expected.size()>1?1:0];check(offer.base_id==row.base_id && offer.color==row.color && offer.price_cents==row.price_cents,"Dealer selection returned wrong offer");selected=true;};
        options.observe=[&](unsigned frame,std::string_view,const SimulationNavigation&,const Image&){if(frame==6 && (name=="toyota-used-buy.htm" || name=="toyota-special.htm"))platform.save_frame(std::filesystem::path(argv[2])/(name+".bmp"));};
        check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && saw_list && (selected || expected.empty()),"Dealer list lifecycle");
        if(!expected.empty()){
            bool detail=false,back=false;options.dealer_offer={};options.max_frames=12;
            options.before_frame=[&](unsigned frame){if(frame==2)key(SDL_SCANCODE_DOWN,true);if(frame==3)key(SDL_SCANCODE_DOWN,false);if(frame==4)key(SDL_SCANCODE_X,true);if(frame==5)key(SDL_SCANCODE_X,false);if(frame==8)key(SDL_SCANCODE_V,true);if(frame==9)key(SDL_SCANCODE_V,false);};
            options.observe=[&](unsigned frame,std::string_view page,const SimulationNavigation&,const Image&){
                if(page.ends_with("-used-info.htm")){detail=true;if(frame==6 && name=="toyota-used-buy.htm")platform.save_frame(std::filesystem::path(argv[2])/"used-car-offer.bmp");}
                if(frame==12 && page==name)back=true;
            };
            options.observe_garage=[&](unsigned frame,const SimulationList& list){if(frame>=8)check(list.selected()==(expected.size()>1?1:0),"Returning from offer lost selected row");};
            check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && detail && back,"Dealer offer open/back lifecycle");
        }
        check(state==before,"Browsing dealer altered game save");++pages;std::cout<<name<<": "<<expected.size()<<" offers\n";
    }
    // The supplied pages use list widgets only for the six Japanese used-car
    // lots; new/special showrooms use direct car-code links instead.
    check(pages==6,"Dealer list coverage changed");std::cout<<"PASS: "<<pages<<" original dealer list pages, real offers/prices, keyboard selection and unchanged save\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
