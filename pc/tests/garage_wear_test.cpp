#include "race.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_X;event.key.down=down;check(SDL_PushEvent(&event),"Wear input");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    for(unsigned dirt:{0u,2048u,4096u}){
        auto car=db.settings("tspnn",0);car[90]=std::uint8_t(dirt);car[91]=std::uint8_t(dirt>>8);auto request=resolve_simulation_time_trial(system,db,car,0);
        RaceOptions live;live.fast=true;live.max_frames=350;live.garage_settings=car;unsigned callbacks=0,result=0;std::vector<unsigned> travel;std::optional<RaceReplay> saved;
        live.before_frame=[](unsigned){key(true);};live.observe=[&](unsigned,const CarSlot& slot,const Image&){travel.push_back(slot.phys.travel);};
        live.garage_dirt_updated=[&](unsigned value){++callbacks;result=value;};live.recorded=[&](RaceReplay value){saved=std::move(value);};
        check(run_race(platform,argv[1],request,live)==RaceAction::FrameLimit && callbacks==1 && saved,"Missing wear report");
        check(travel.front()==(std::uint64_t(dirt)*600000>>12) && travel.back()>travel.front(),"Original travel seed/accumulation missing");
        check(result==std::min<std::uint64_t>(4096,std::uint64_t(travel.back())*4096/600000) && (dirt!=4096 || result==4096),"Dirt conversion/saturation");
        key(false);platform.poll();unsigned played=0;RaceOptions playback;playback.fast=true;playback.max_frames=360;playback.replay=&*saved;
        playback.garage_dirt_updated=[](unsigned){throw std::runtime_error("Replay attempted wear commit");};
        playback.observe=[&](unsigned,const CarSlot& slot,const Image&){check(played<travel.size() && slot.phys.travel==travel[played++],"Replay travel mismatch");};
        check(run_race(platform,argv[1],request,playback)==RaceAction::Back && played==travel.size(),"Wear replay termination");
    }
    std::cout<<"PASS: clean/partial/full dirt, original travel accumulation, saturation and replay isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
