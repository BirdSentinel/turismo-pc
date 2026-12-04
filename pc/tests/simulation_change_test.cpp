#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "save_game.hpp"
#include <iostream>
#include <queue>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
SDL_Scancode direction_to(const SimulationLayout& layout,const SimulationNavigation& nav,std::string_view target){
    auto rects=nav.rectangles();std::queue<std::pair<int,SDL_Scancode>> queue;std::set<int> visited;
    queue.push({nav.focused(),SDL_SCANCODE_UNKNOWN});visited.insert(nav.focused());
    while(!queue.empty()){auto [index,first]=queue.front();queue.pop();check(index>=0,"Missing cursor focus");auto r=rects[index];
        for(auto [dir,key]:{std::pair{8u,SDL_SCANCODE_UP},std::pair{2u,SDL_SCANCODE_DOWN},std::pair{4u,SDL_SCANCODE_LEFT},std::pair{6u,SDL_SCANCODE_RIGHT}}){
            SimulationNavigation probe;probe.set_rectangles(rects);probe.point(r.x+r.w/2,r.y+r.h/2);auto next=probe.navigate(dir);if(next<0)continue;auto move=first==SDL_SCANCODE_UNKNOWN?key:first;
            if(layout.link_at(probe.target_x(),probe.target_y())==target)return move;
            if(visited.insert(next).second)queue.push({next,move});
        }
    }throw std::runtime_error("Command unreachable using original cursor navigation");
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;SimulationResources resources(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    Bytes state(46048);SimulationState game(state);game.enter();game.buy_car(db,1,0,100);game.buy_car(db,2,1,100);
    auto before=state;SimulationScreenOptions options;options.initial_page="garage.htm";options.game=&game;options.fast=true;options.max_frames=500;
    unsigned phase=0;bool saw_notice=false,returned=false,saw_spec=false,saw_parts=false,saw_info=false;SDL_Scancode scheduled=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
    options.before_frame=[&](unsigned f){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}
        if(f==2)scheduled=SDL_SCANCODE_DOWN;if(f==4)scheduled=SDL_SCANCODE_X;
        if(scheduled!=SDL_SCANCODE_UNKNOWN){held=scheduled;scheduled=SDL_SCANCODE_UNKNOWN;key(held,true);}
    };
    std::filesystem::create_directories(argv[2]);
    options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image&){
        if(page=="garage-car.htm" && phase==0){check(game.current_car()==0,"Inspecting a car changed driving selection");platform.save_frame(std::filesystem::path(argv[2])/"garage-car.bmp");phase=1;}
        if(page.starts_with("ci")){
            check(game.current_car()==0,"INFO page changed selected car");
            if(!saw_info){platform.save_frame(std::filesystem::path(argv[2])/"car-info.bmp");saw_info=true;scheduled=SDL_SCANCODE_V;}return;
        }
        if(page=="car-spec.htm"){
            check(game.current_car()==0,"Specification page changed selected car");
            if(!saw_spec){platform.save_frame(std::filesystem::path(argv[2])/"car-spec.bmp");saw_spec=true;}
            if(held==SDL_SCANCODE_UNKNOWN && scheduled==SDL_SCANCODE_UNKNOWN && !nav.gliding()){
                if(saw_parts)scheduled=SDL_SCANCODE_V;
                else {SimulationLayout layout(resources.page(page));scheduled=layout.link_at(nav.target_x(),nav.target_y())=="CARSPEC_2"?SDL_SCANCODE_X:direction_to(layout,nav,"CARSPEC_2");}
            }return;
        }
        if(page=="car-spec2.htm"){
            check(game.current_car()==0,"Parts page changed selected car");
            if(!saw_parts){platform.save_frame(std::filesystem::path(argv[2])/"car-spec-parts.bmp");saw_parts=true;}
            if(held==SDL_SCANCODE_UNKNOWN && scheduled==SDL_SCANCODE_UNKNOWN && !nav.gliding()){
                SimulationLayout layout(resources.page(page));scheduled=layout.link_at(nav.target_x(),nav.target_y())=="CARSPEC_1"?SDL_SCANCODE_X:direction_to(layout,nav,"CARSPEC_1");
            }return;
        }
        if(page=="change.htm"){
            check(game.current_car()==1,"Change did not immediately select inspected car");
            if(!saw_notice)platform.save_frame(std::filesystem::path(argv[2])/"change-notice.bmp");saw_notice=true;phase=2;
        }
        if(page=="garage-car.htm" && phase==2){phase=3;scheduled=SDL_SCANCODE_V;return;}
        if(page=="garage.htm" && phase==3){returned=true;return;}
        if(held!=SDL_SCANCODE_UNKNOWN || scheduled!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
        if(phase==1 || phase==2){auto target=phase==1?(!saw_info?"CARINFO_MORE":saw_spec?"CARINFO_CHANGE":"CARINFO_SPEC"):"OK";SimulationLayout layout(resources.page(page));
            if(layout.link_at(nav.target_x(),nav.target_y())==target)scheduled=SDL_SCANCODE_X;
            else scheduled=direction_to(layout,nav,target);
        }
    };
    check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && saw_notice && returned && saw_spec && saw_parts && saw_info,"INFO/specification/parts/change notice/back lifecycle");
    auto expected=before;expected[88]=1;check(state==expected,"Change altered unrelated save fields");
    auto saved=pack_game_save(state);Bytes loaded(46048);unpack_game_save(loaded,saved);check(SimulationState(loaded).current_car()==1,"Changed car did not persist");
    std::cout<<"PASS: inspect second garage car without changing selection, original Change immediate commit, notice OK, return to garage and save persistence\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
