#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "simulation_courses.hpp"
#include "race.hpp"
#include "license_session.hpp"
#include "championship_session.hpp"
#include "sequence_player.hpp"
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
    check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SimulationResources resources(argv[1]);
    std::map<std::string,std::string> pages;
    for(auto& name:resources.names()){auto page=resources.page(name);if(!resources.has_image(page.background))continue;
        for(auto& link:SimulationLayout(page).links)if(simulation_license_command(link.target))pages.try_emplace(link.target,name);}
    check(pages.size()==24,"Original license link coverage");unsigned notices=0,launches=0;
    check(!simulation_license_command("license_b1") && !simulation_license_command("LICENSE_B0") && !simulation_license_command("LICENSE_IA8junk"),"Invalid command accepted");
    for(auto& [command,origin]:pages)for(unsigned variant=0;variant<3;++variant){
        Bytes state(46048);SimulationState game(state);game.enter();
        // No garage is needed. Variants isolate the previous-tier and seven-test gates.
        if(variant==1)for(unsigned g=0;g<3;++g)state[11163+8*g]=1;
        if(variant==2)std::fill_n(state.begin()+11156,24,1);
        auto before=state;auto request=*simulation_license_command(command);
        auto notice=request.test==7?(variant==2?std::string_view{}:std::string_view{"get-license.htm"}):
            (request.group && !variant?(request.group==1?std::string_view{"need-b.htm"}:std::string_view{"need-a.htm"}):std::string_view{});
        check(simulation_license_notice(game.license_records(),request)==notice,"License admission rules");
        bool seen=false,launched=false,done=false;SDL_Scancode scheduled=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
        SimulationScreenOptions options;options.initial_page=origin;options.game=&game;options.fast=true;options.max_frames=60;
        SequenceBank song(resources.sequence_bytes("wash.seq"));SequencePlayer reference(song,InstrumentSoundBank(resources.image_bytes("gt.ins")),0x1520);reference.play(0);
        unsigned music_frames=0;
        options.observe_music=[&](unsigned,int current,std::span<const std::int16_t> pcm){check(current==3,"License entry/return music missing");auto expected=reference.render(unsigned(pcm.size()/2));check(std::equal(pcm.begin(),pcm.end(),expected.begin()),"License return sequence mismatch");++music_frames;};
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(scheduled!=SDL_SCANCODE_UNKNOWN){held=scheduled;scheduled=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.license=[&](const SimulationLicenseRequest& exam){check(notice.empty() && !launched && exam.group==request.group && exam.test==request.test,"Incorrect license launch");launched=true;++launches;
            reference.stop();reference.play(song,0);check(platform.queued_music_frames()==0,"Menu music leaked into license race");
            if(command=="LICENSE_B1" && variant==2){
                if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;}scheduled=SDL_SCANCODE_UNKNOWN;platform.poll();
                LicenseAttemptOptions attempt;attempt.race.fast=true;attempt.race.max_frames=4;
                attempt.race.before_frame=[](unsigned f){if(f==2)key(SDL_SCANCODE_BACKSPACE,true);};
                auto result=run_license_attempt(platform,argv[1],game,exam.group,exam.test,attempt);
                check(result.action==RaceAction::Back && !result.award,"Live menu/license abort handoff");
                key(SDL_SCANCODE_BACKSPACE,false);platform.poll();
            }else game.advance_day();return false;};
        options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image& image){check(image.width==640 && image.height==480,"License menu resolution");if(done)return;
            if(launched){check(page==request.return_page,"License return page");done=true;return;}
            std::string target;
            if(page==origin){if(seen){done=true;return;}target=command;}
            else {check(!notice.empty() && page==notice,"Incorrect license notice");if(!seen){seen=true;++notices;}
                auto layout=SimulationLayout(resources.page(page));check(!layout.links.empty(),"Notice lacks confirmation");target=layout.links.front().target;}
            if(held!=SDL_SCANCODE_UNKNOWN || scheduled!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            SimulationLayout layout(resources.page(page));scheduled=layout.link_at(nav.target_x(),nav.target_y())==target?SDL_SCANCODE_X:direction_to(layout,nav,target);
        };
        check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && done,"License menu flow incomplete");
        if(launched){SimulationState expected(before);expected.advance_day();}
        check(state==before && platform.queued_audio_frames()==0,"License routing changed state or doubled day");
        check(music_frames==60 && platform.queued_music_frames()==0,"License music coverage/cleanup");
        if(held!=SDL_SCANCODE_UNKNOWN)key(held,false);platform.poll();
    }
    check(notices==20 && launches==52,"License flow counts");
    std::cout<<"PASS: all 24 original license links, 20 rejection/return and 52 admitted/return flows; no garage required, held-input isolation, no extra day\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
