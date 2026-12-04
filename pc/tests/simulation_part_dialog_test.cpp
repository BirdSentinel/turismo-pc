#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "simulation_shop.hpp"
#include <queue>
#include <set>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
SDL_Scancode direction_to(const SimulationLayout& layout,const SimulationNavigation& nav,std::string_view target){
    auto rects=nav.rectangles();std::queue<std::pair<int,SDL_Scancode>> queue;std::set<int> visited;queue.push({nav.focused(),SDL_SCANCODE_UNKNOWN});visited.insert(nav.focused());
    while(!queue.empty()){auto [index,first]=queue.front();queue.pop();check(index>=0,"Missing focus");auto r=rects[index];
        for(auto [dir,key]:{std::pair{8u,SDL_SCANCODE_UP},std::pair{2u,SDL_SCANCODE_DOWN},std::pair{4u,SDL_SCANCODE_LEFT},std::pair{6u,SDL_SCANCODE_RIGHT}}){
            SimulationNavigation probe;probe.set_rectangles(rects);probe.point(r.x+r.w/2,r.y+r.h/2);auto next=probe.navigate(dir);if(next<0)continue;auto move=first==SDL_SCANCODE_UNKNOWN?key:first;
            if(layout.link_at(probe.target_x(),probe.target_y())==target)return move;if(visited.insert(next).second)queue.push({next,move});
        }
    }throw std::runtime_error("Part command unreachable: "+std::string(target));
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;SimulationResources resources(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    unsigned fixture=0;for(unsigned id=1;id<=db.row_count(0);++id){auto row=db.row(0,id);CarSettings car{};std::copy_n(row.begin(),96,car.begin());auto page=simulation_shop_page(db,car,"trd-muffler1.htm");if(page && page->offer){fixture=id;break;}}
    check(fixture!=0,"No Toyota fixture");std::filesystem::create_directories(argv[2]);
    for(unsigned scenario=0;scenario<7;++scenario){
        Bytes state(46048);SimulationState game(state);game.enter();game.buy_car(db,fixture,0,100);if(scenario==2)for(unsigned i=68;i<72;++i)state[i]=0;
        if(scenario==4 || scenario==6)for(unsigned i=0;i<4;++i)state[68+i]=(1000000u>>(8*i))&255;
        std::string origin=scenario==6?"trd-others1.htm":scenario==3?"trd-others21.htm":scenario==4?"trd-others23.htm":"trd-muffler1.htm";
        auto offer=simulation_shop_page(db,game.car(0),origin)->offer;check(bool(offer),"Missing scenario part");
        if(scenario==5)check(game.buy_part(db,offer->type,offer->id)==PartPurchase::Stored,"Owned fixture purchase");
        auto before=state;auto car_before=game.car(0);unsigned credits=game.credits();unsigned blocked_attempts=0;
        bool submitted=false,done=false,saw_confirm=false,saw_result=false;SDL_Scancode scheduled=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
        unsigned color_changes=0;
        SimulationScreenOptions options;options.initial_page=origin;options.game=&game;options.fast=true;options.max_frames=160;
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(scheduled!=SDL_SCANCODE_UNKNOWN){held=scheduled;scheduled=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.observe=[&](unsigned frame,std::string_view page,const SimulationNavigation& nav,const Image&){
            if(done)return;std::string target;
            if(scenario==5){check(page==origin,"Owned part opened purchase dialog");if(frame>=80){check(blocked_attempts>=2,"Owned BUY not exercised");platform.save_frame(std::filesystem::path(argv[2])/"part-already-owned.bmp");done=true;return;}}
            if(page==origin){if(submitted){done=true;return;}target=scenario==6 && color_changes<3?"CARINFO_COLOR_NEXT":"BUY";if(scenario==6 && color_changes==3)platform.save_frame(std::filesystem::path(argv[2])/"racing-conversion.bmp");}
            else if(page=="buy-confirm.htm" || page=="buy-parts-conf2.htm"){check(state==before,"Premature purchase");saw_confirm=true;target=scenario==0?"CANCEL":page=="buy-confirm.htm"?"BUY_OK":"DO_OK";}
            else if(page=="buy-parts-conf.htm"){check(scenario==1 && game.car(0)==car_before && game.owns_part(db,offer->type,offer->id),"Stored part changed car before fitting");target="BUY_PUTON_OK";}
            else if(page=="puton.htm" || page=="puton2.htm"){saw_result=true;target="OK";platform.save_frame(std::filesystem::path(argv[2])/(scenario==1?"part-fitted.bmp":"weight-fitted.bmp"));}
            else if(page=="more-money.htm"){check(scenario==2,"Unexpected insufficient money");saw_result=true;target="POOR_OK";}
            else if(page=="needst2.htm"){check(scenario==4,"Unexpected weight prerequisite");saw_result=true;target="NEEDST2_OK";}
            if(target.empty() || held!=SDL_SCANCODE_UNKNOWN || scheduled!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            SimulationLayout layout(resources.page(page));if(layout.link_at(nav.target_x(),nav.target_y())==target){scheduled=SDL_SCANCODE_X;if(target=="CARINFO_COLOR_NEXT")++color_changes;if(scenario==5 && target=="BUY")++blocked_attempts;if(page=="buy-confirm.htm" || page=="buy-parts-conf2.htm")submitted=true;}else scheduled=direction_to(layout,nav,target);
        };
        run_simulation_screen(platform,argv[1],options);check(done && (scenario==5 || (saw_confirm && (scenario==0 || saw_result))),"Part dialog did not complete");
        if(scenario==0 || scenario==2 || scenario==4 || scenario==5)check(state==before,"Cancelled/failed dialog changed state");
        else {auto expected=simulation_part_preview(db,car_before,*offer);if(scenario==6){expected[24]=expected[25]=0;expected[1]=(expected[1]&15)|16;}
            check(game.car(0)==expected && game.credits()==(credits*100-offer->price_cents)/100,"Incorrect installed car or price");}
    }
    std::cout<<"PASS: cancel, purchase/store/fit, insufficient funds, permanent upgrade and weight prerequisite dialogs\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
