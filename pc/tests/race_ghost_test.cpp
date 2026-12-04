#include "race.hpp"
#include "replay_file.hpp"
#include "simulation_shop.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Ghost test input");}
using Snapshot=std::vector<int>;
Snapshot snapshot(const CarSlot& slot){const auto& c=slot.phys;Snapshot out;
    out.insert(out.end(),std::begin(c.pos),std::end(c.pos));
    out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));out.insert(out.end(),std::begin(c.axis_y),std::end(c.axis_y));
    out.insert(out.end(),{c.fwd_speed,c.rpm,c.lap,c.rank,c.course_sector,c.course_dist,int(slot.car_index)});return out;}
int main(int argc,char** argv){try{
    // This fixture injects a fixed keyboard trace; physical pads must not
    // contribute input differently to its separate baseline and ghost runs.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    check(argc==3,"Need data and output path");Platform platform;SystemData system(argv[1]);
    CarDatabase database{std::filesystem::path(argv[1])};
    for(bool simulation:{false,true}){
    auto stock=database.settings("tstln",0);auto parts=simulation_shop_parts(database,stock,30);check(!parts.empty(),"Missing ghost racing conversion");
    auto modified=simulation_part_preview(database,stock,parts.front());modified[1]=(modified[1]&15)|16;modified[93]=modified[94]=1;
    ArcadeRaceSelection selection;selection.mode=1;selection.model=1;selection.handling=1;selection.gear=1;
    auto request=resolve_race(system,selection);std::optional<RaceReplay> recorded;
    if(simulation)request=resolve_simulation_time_trial(system,database,modified,0);
    std::vector<Snapshot> expected_ghost,expected_player;
    RaceOptions record;record.fast=true;record.max_frames=330;
    if(simulation)record.garage_settings=modified;
    record.before_frame=[](unsigned f){if(f==1)key(SDL_SCANCODE_X,true);if(f==280)key(SDL_SCANCODE_LEFT,true);if(f==300)key(SDL_SCANCODE_LEFT,false);};
    record.recorded=[&](RaceReplay value){recorded=std::move(value);};
    record.observe=[&](unsigned,const CarSlot& car,const Image&){expected_ghost.push_back(snapshot(car));};
    check(run_race(platform,argv[1],request,record)==RaceAction::FrameLimit && recorded.has_value(),"Missing ghost recording");
    // Exercise the same codec used by saved replay/ghost files.
    auto saved=unpack_replay_file(pack_replay_file(*recorded,system),system);
    key(SDL_SCANCODE_X,false);platform.poll();selection.model=0;selection.handling=0;selection.gear=0;
    auto player_request=resolve_race(system,selection);
    if(simulation)player_request=resolve_simulation_time_trial(system,database,stock,0);
    RaceOptions run;run.fast=true;run.max_frames=350;
    if(simulation)run.garage_settings=stock;
    run.before_frame=[](unsigned f){if(f==275)key(SDL_SCANCODE_X,true);if(f==340)key(SDL_SCANCODE_X,false);
        if(f==300 || f==305)key(SDL_SCANCODE_RETURN,true);if(f==301 || f==306)key(SDL_SCANCODE_RETURN,false);
        if(f==301 || f==302)key(SDL_SCANCODE_DOWN,f==301);
        if(f==302)key(SDL_SCANCODE_X,false);if(f==303)key(SDL_SCANCODE_X,true);
        if(f==320 || f==342)key(SDL_SCANCODE_BACKSPACE,true);if(f==321 || f==343)key(SDL_SCANCODE_BACKSPACE,false);};
    run.observe=[&](unsigned,const CarSlot& car,const Image&){expected_player.push_back(snapshot(car));};
    check(run_race(platform,argv[1],player_request,run)==RaceAction::FrameLimit,"Ghost-free baseline");
    run.ghost=&saved;unsigned samples=0;std::vector<bool> visibility;
    run.ghost_visibility_changed=[&](bool visible){visibility.push_back(visible);};
    run.observe_ghost=[&](unsigned f,const CarSlot& car,bool active){
        unsigned advanced=f<300?f:f<=305?299:f-6;
        check(active==(advanced<=expected_ghost.size()),"Ghost end-of-stream lifetime");
        if(active){check(snapshot(car)==expected_ghost[advanced-1],"Ghost physics diverged from recorded car");
            if(f<300 || f>305)++samples;}};
    run.observe=[&](unsigned f,const CarSlot& car,const Image&){
        check(snapshot(car)==expected_player[f-1],"Ghost affected live player physics");
        if(f==304 || f==326){std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/((simulation?"simulation-":"time-attack-")+std::string(f==304?"pause.bmp":"ghost.bmp")));}};
    check(run_race(platform,argv[1],player_request,run)==RaceAction::FrameLimit && samples==330,"Ghost session completion");
    check(visibility==std::vector<bool>{false,true,false},"Pause/Select ghost visibility transitions");
    check(platform.queued_audio_frames()==0,"Ghost session audio leak");
    auto wrong=player_request;wrong.course_id^=1;bool rejected=false;
    try{run_race(platform,argv[1],wrong,run);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"Wrong-course ghost accepted");
    wrong=player_request;wrong.selection.mode=6;rejected=false;
    try{run_race(platform,argv[1],wrong,run);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"Hi-Fi ghost accepted");
    auto mixed=saved;if(simulation)mixed.garage_settings.reset();else mixed.garage_settings=stock;
    run.ghost=&mixed;rejected=false;try{run_race(platform,argv[1],player_request,run);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"Mixed Arcade/Simulation ghost accepted");
    for(auto code:{SDL_SCANCODE_X,SDL_SCANCODE_LEFT,SDL_SCANCODE_RETURN,SDL_SCANCODE_DOWN,SDL_SCANCODE_BACKSPACE})key(code,false);platform.poll();
    }
    std::cout<<"PASS: Arcade and converted garage ghosts follow 330 recorded physics frames, expire at stream end, preserve 350 live player frames and reject incompatible races\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
