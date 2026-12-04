#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "simulation_courses.hpp"
#include "race.hpp"
#include "championship_session.hpp"
#include "speed_test_session.hpp"
#include <queue>
#include <set>
#include <map>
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
    check(argc==2 || (argc==3 && std::string(argv[2])=="speed"),"Need data [speed]");const bool speed_only=argc==3;Platform platform;SimulationResources resources(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    std::map<std::string,std::string> pages;
    for(auto& name:resources.names()){auto page=resources.page(name);if(!resources.has_image(page.background))continue;
        for(auto& link:SimulationLayout(page).links)if(simulation_event_command(link.target))pages.try_emplace(link.target,name);}
    check(pages.size()==25,"Original event link coverage");unsigned notices=0,launches=0,live_sessions=0,speed_sessions=0;std::set<unsigned> mapped;bool ending_return_verified=false;
    for(auto& [command,origin]:pages)if(auto series=simulation_championship_series(*simulation_event_command(command)))mapped.insert(*series);
    check(mapped.size()==22 && *mapped.begin()==0 && *mapped.rbegin()==21,"Incomplete championship/endurance command mapping");
    check(!simulation_championship_series(*simulation_event_command("SPECIAL_HIFI")) && !simulation_championship_series(*simulation_event_command("SPECIAL_DS")),"Dormant events routed to a championship");
    // The dispatcher retains these commands, but the supplied pages expose neither.
    check(simulation_event_command("SPECIAL_HIFI")->course==10 && simulation_event_command("SPECIAL_DS")->course==11,"Dormant event command mapping");
    check(!simulation_event_command("champ_cs") && !simulation_event_command("CHAMP_CSjunk"),"Non-original command accepted");
    for(const auto& [command,origin]:pages)for(unsigned variant=0;variant<3;++variant){
        auto candidate=*simulation_event_command(command);if(speed_only && (candidate.group!=SimulationEventGroup::SpecialEvent || candidate.event>=3))continue;
        Bytes state(46048);SimulationState game(state);game.enter();if(variant)game.buy_car(db,1,0,100);
        if(variant==2)for(unsigned i=0;i<3;++i){state[11163+8*i]=1;state[16556+i]=1;}
        auto before=state;auto request=*simulation_event_command(command);std::optional<CarSettings> car;if(variant)car=game.car(0);
        auto rejection=simulation_entry_notice(db,car?&*car:nullptr,request.group,request.event,game.entry_progress());
        bool seen=false,launched=false,done=false;SDL_Scancode scheduled=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
        SimulationScreenOptions options;options.initial_page=origin;options.game=&game;options.fast=true;options.max_frames=60;
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(scheduled!=SDL_SCANCODE_UNKNOWN){held=scheduled;scheduled=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.event=[&](const SimulationEventRequest& event,CarSettings selected){check(!rejection && !launched && selected==*car,"Invalid event admission/car");
            check(event.group==request.group && event.event==request.event && event.mode==request.mode && event.selection==request.selection && event.course==request.course,"Wrong event handoff");launched=true;++launches;
            if(auto series=simulation_championship_series(event)){
                if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;}scheduled=SDL_SCANCODE_UNKNOWN;platform.poll();
                ChampionshipSessionOptions session;session.pit.menu.fast=true;session.pit.menu.max_frames=30;
                unsigned pits=0;session.observe_stage=[&](const ChampionshipProgress& progress){
                    check(progress.race().series==*series && progress.round()==0,"Wrong live event series/round");
                    check(progress.step()==(pits?ChampionshipStep::FinalPit:ChampionshipStep::QualifyingPit),"Unexpected live event stage");++pits;};
                session.pit.menu.before_frame=[&](unsigned frame){
                    if(frame==1){key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_LEFT,false);key(SDL_SCANCODE_V,false);}
                    if(frame==3)key(SDL_SCANCODE_V,true);
                    if(frame==4)key(SDL_SCANCODE_V,false);
                    if(frame==18){key(SDL_SCANCODE_LEFT,true);key(SDL_SCANCODE_X,true);}
                    if(frame==19){key(SDL_SCANCODE_LEFT,false);key(SDL_SCANCODE_X,false);}
                };
                check(run_championship_session(platform,argv[1],game,*series,session)==RaceAction::Back && pits==2,"Live event did not skip qualifying and exit final pit");
                key(SDL_SCANCODE_LEFT,false);key(SDL_SCANCODE_X,false);platform.poll();++live_sessions;
                // Original championship owns day advancement; the outer menu must not add another day.
                SimulationState expected(before);expected.advance_day();
            }else if(event.group==SimulationEventGroup::SpecialEvent && event.event<3){
                if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;}scheduled=SDL_SCANCODE_UNKNOWN;platform.poll();
                SpeedTestSessionOptions session;session.race.fast=session.menu.fast=true;session.race.max_frames=10;session.menu.max_frames=10;unsigned frames=0;
                session.race.before_frame=[](unsigned f){key(SDL_SCANCODE_BACKSPACE,f==3);};
                session.race.observe=[&](unsigned,const CarSlot&,const Image& image){++frames;check(image.width==320 && image.height==240,"Speed entry race resolution");};
                session.menu.before_frame=[](unsigned f){key(SDL_SCANCODE_BACKSPACE,false);key(SDL_SCANCODE_V,f==3);};
                check(run_speed_test_session(platform,argv[1],game,event.event,session)==RaceAction::Back && frames==2,"Live speed event did not reach race and return");
                key(SDL_SCANCODE_BACKSPACE,false);key(SDL_SCANCODE_V,false);platform.poll();++speed_sessions;
            }
            return false;};
        options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image& image){check(image.width==640 && image.height==480,"Event page dimensions");if(done)return;
            if(launched){check(page==request.return_page,"Wrong event return page");done=true;return;}
            std::string target;
            if(page==origin){if(seen){done=true;return;}target=command;}
            else {check(rejection && page==simulation_entry_notice_page(rejection),"Wrong entry rejection page");if(!seen){seen=true;++notices;}
                auto layout=SimulationLayout(resources.page(page));check(!layout.links.empty(),"Notice lacks confirmation");target=layout.links.front().target;}
            if(held!=SDL_SCANCODE_UNKNOWN || scheduled!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            SimulationLayout layout(resources.page(page));scheduled=layout.link_at(nav.target_x(),nav.target_y())==target?SDL_SCANCODE_X:direction_to(layout,nav,target);
        };
        check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && done,"Event screen flow incomplete");
        check(state==before && platform.queued_audio_frames()==0,"Event routing changed save/audio state");
        if(held!=SDL_SCANCODE_UNKNOWN)key(held,false);platform.poll();
        if(!speed_only && variant==2 && !rejection && simulation_championship_series(request)==3){
            // Enter through a real admitted event link, then exercise the live
            // completion stage without repeating the full campaign.
            unsigned cap=2000000000;for(unsigned i=0;i<4;++i)state[68+i]=cap>>(8*i);
            auto expected=state;SimulationState expected_game(expected);expected_game.advance_day();
            expected_game.award_championship(SystemData(argv[1]),db,3,0,123,456);
            done=seen=launched=false;held=scheduled=SDL_SCANCODE_UNKNOWN;
            options.event_returns_to_title=[&]{return ending_return_verified;};
            options.event=[&](const SimulationEventRequest&,CarSettings){
                launched=true;if(held!=SDL_SCANCODE_UNKNOWN)key(held,false);held=scheduled=SDL_SCANCODE_UNKNOWN;platform.poll();
                ChampionshipSessionOptions completion;completion.prize_seed=123;completion.paint_seed=456;
                completion.ending.fast=true;completion.ending.max_ticks=110;
                completion.ending.before_tick=[](unsigned tick){key(SDL_SCANCODE_RETURN,tick==3);};
                completion.ending_finished=[&]{ending_return_verified=true;};
                check(finish_championship_session(platform,argv[1],game,3,0,completion)==RaceAction::Back,"Ending completion did not return");return false;
            };
            check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::Title && ending_return_verified,"Completed ending reopened event page instead of front end");
            check(state==expected && platform.queued_audio_frames()==0,"Ending front-end handoff lost rewards/state");
            key(SDL_SCANCODE_RETURN,false);platform.poll();
        }
    }
    check(speed_sessions==6,"Incomplete live speed entry coverage");if(!speed_only){check(live_sessions>0,"No live championship handoff exercised");check(ending_return_verified,"Missing ending-to-front-end route");}
    std::cout<<"PASS: 25 original event links, all 22 championship mappings, "<<notices<<" rejection/return flows, "<<launches<<" admitted flows, "<<live_sessions<<" live two-pit session/return flows; expected day-only save changes\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}

