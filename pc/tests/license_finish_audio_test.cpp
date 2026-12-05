// License finish, as the original: license_result_eval sets finish phase 3 with
// timer = frame_rate, the field keeps running (cars, car audio) for
// frame_rate + 1 more ticks, then phase 4 pauses the race (update_license_screen)
// and update_race_audio keys the car voices off with stop_car_sounds.
#include "race.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
static void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    constexpr unsigned rate=30;
    auto request=resolve_license_race(system,db,0,0);RaceOptions options;options.fast=true;options.max_frames=3000;
    options.license=LicenseRace{0,0};options.license_briefing=false;
    std::optional<unsigned> goal;double racing=0;unsigned racing_frames=0;std::vector<double> after;std::vector<std::array<int,3>> positions;
    // Hold the throttle, then press Start once the result screen is up.
    options.before_frame=[&](unsigned f){key(SDL_SCANCODE_X,!goal);key(SDL_SCANCODE_RETURN,goal && f==*goal+rate*3);};
    options.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){
        if(!goal && cars[0].phys.finished)goal=frame;
        if(goal)positions.push_back({cars[0].phys.pos[0],cars[0].phys.pos[1],cars[0].phys.pos[2]});};
    options.observe_audio=[&](unsigned frame,std::span<const std::int16_t> pcm){double e=0;for(auto v:pcm)e+=double(v)*v;e=std::sqrt(e/std::max<std::size_t>(1,pcm.size()));
        if(!goal){if(frame>300){racing+=e;++racing_frames;}}else after.push_back(e);};
    std::optional<LicenseRaceResult> result;options.license_completed=[&](const LicenseRaceResult& r){result=r;};
    auto action=run_race(platform,argv[1],request,options);key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_RETURN,false);platform.poll();
    check(goal && racing_frames>0 && action==RaceAction::Back && result,"License did not reach its result screen");
    check(positions.size()>rate+10 && after.size()>rate+10,"Too few frames after the goal");
    // Goal frame = index 0. Ticks 1..rate+1 are phase 3 (car moves), from rate+2 the race is paused.
    const bool rolled=positions[rate+1]!=positions[0];
    check(positions[rate+2]==positions[rate+1] && positions.back()==positions[rate+1],"Car must stop at the phase 4 pause");
    const double driving=racing/racing_frames;double tail=0;for(std::size_t i=after.size()-20;i<after.size();++i)tail+=after[i];tail/=20;
    std::cout<<"goal frame "<<*goal<<" outcome "<<result->outcome<<" medal "<<result->medal<<" time "<<result->time_ms<<" ms; rolled in phase 3 "<<rolled<<"; rms driving "<<int(driving)
        <<", phase 3 (+"<<rate/2<<") "<<int(after[rate/2])<<", after pause "<<int(tail)<<'\n';
    check(after[rate/2]>driving*0.05,"Car audio must keep sounding during phase 3");
    check(tail<driving*0.05,"Car voices still sound after the phase 4 pause");
    std::cout<<"PASS: license phase 3 roll-out with live audio, phase 4 pause keys the car voices off\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
