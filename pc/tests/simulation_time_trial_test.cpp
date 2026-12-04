#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "simulation_courses.hpp"
#include "race.hpp"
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
        for(auto [dir,button]:{std::pair{8u,SDL_SCANCODE_UP},std::pair{2u,SDL_SCANCODE_DOWN},std::pair{4u,SDL_SCANCODE_LEFT},std::pair{6u,SDL_SCANCODE_RIGHT}}){
            SimulationNavigation probe;probe.set_rectangles(rects);probe.point(r.x+r.w/2,r.y+r.h/2);auto next=probe.navigate(dir);if(next<0)continue;auto move=first==SDL_SCANCODE_UNKNOWN?button:first;
            if(layout.link_at(probe.target_x(),probe.target_y())==target)return move;if(visited.insert(next).second)queue.push({next,move});
        }
    }throw std::runtime_error("Course command unreachable: "+std::string(target));
}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");Platform platform;SimulationResources resources(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};SystemData system(argv[1]);
    std::array<std::string,21> pages;
    for(auto& name:resources.names()){
        auto page=resources.page(name);if(!resources.has_image(page.background))continue;
        for(auto& link:SimulationLayout(page).links)if(auto index=simulation_course_command(link.target);index && pages[*index].empty())pages[*index]=name;
    }
    for(auto& page:pages)check(!page.empty(),"Missing original course link");
    check(!simulation_course_command("COURSEH1") && !simulation_course_command("COURSE1junk"),"Non-TT command accepted");
    for(unsigned scenario=0;scenario<24;++scenario){
        unsigned course=scenario<21?scenario:0;bool empty=scenario==21,close=scenario==23,exit_pause=scenario==22;
        Bytes state(46048);SimulationState game(state);game.enter();if(!empty)game.buy_car(db,1,0,100);auto before=state;
        bool launched=false,notice=false,done=false;unsigned calls=0;SDL_Scancode scheduled=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
        SimulationScreenOptions options;options.initial_page=pages[course];options.game=&game;options.fast=true;options.max_frames=100;
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(scheduled!=SDL_SCANCODE_UNKNOWN){held=scheduled;scheduled=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.time_trial=[&](unsigned selected,CarSettings car){
            check(!empty && selected==course && car==game.car(0),"Wrong course/garage handoff");check(++calls==1,"Held confirm relaunched race");
            auto request=resolve_simulation_time_trial(system,db,car,selected);
            check(request.course_id==system.course_index(std::string(simulation_course_names[course])) && request.course_code==simulation_course_names[course],"Wrong Simulation course asset");
            check(request.menu_course_id==request.course_id && request.selection.gear==car[93] && request.selection.handling==car[94],"Wrong garage driving settings");
            RaceOptions race;race.fast=true;race.max_frames=exit_pause?12:3;race.garage_settings=car;
            race.before_frame=[&](unsigned frame){
                if(frame==1 && close){SDL_Event quit{};quit.type=SDL_EVENT_QUIT;check(SDL_PushEvent(&quit),"Quit injection");}
                if(exit_pause){
                    if(frame==1)key(SDL_SCANCODE_X,false);
                    if(frame==2 || frame==3)key(SDL_SCANCODE_RETURN,frame==2);
                    if(frame>=4 && frame<=7)key(SDL_SCANCODE_DOWN,(frame&1)==0);
                    if(frame==8)key(SDL_SCANCODE_X,true);
                }
            };
            auto action=run_race(platform,argv[1],request,race);check(action==(close?RaceAction::Closed:exit_pause?RaceAction::Back:RaceAction::FrameLimit),"Race failed to run/close/exit via pause");launched=true;
            return action==RaceAction::Closed;
        };
        options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image& image){
            check(image.width==640 && image.height==480,"Menu dimensions not restored");
            if(done)return;std::string target;
            if(launched){check(page=="gtf-tt.htm" && game.day()==2,"Original Time Trial return page/day");done=true;return;}
            if(page==pages[course]){if(notice){done=true;return;}target=simulation_course_commands[course];}
            else if(page=="machine.htm"){check(empty && !launched,"Unexpected missing-car notice");notice=true;target="MACHINE_OK";}
            else throw std::runtime_error("Unexpected TT page: "+std::string(page));
            if(held!=SDL_SCANCODE_UNKNOWN || scheduled!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            SimulationLayout layout(resources.page(page));scheduled=layout.link_at(nav.target_x(),nav.target_y())==target?SDL_SCANCODE_X:direction_to(layout,nav,target);
        };
        auto result=run_simulation_screen(platform,argv[1],options);
        check(result==(close?SimulationScreenAction::Closed:SimulationScreenAction::FrameLimit),"Close not propagated to menu");
        if(!close && !empty)before[72]=2;
        check((close?launched:done) && (empty?notice && !launched:launched) && state==before,"Course flow failed or mutated save");
        if(held!=SDL_SCANCODE_UNKNOWN)key(held,false);platform.poll();
    }
    std::cout<<"PASS: 21 original course links launch native garage races; pause exit/menu return, no-car notice, held-input isolation and window-close propagation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
