#include "race.hpp"
#include "replay_camera.hpp"
#include "driver_camera.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Replay test input");}
using Snapshot=std::vector<int>;
Snapshot snapshot(std::span<const CarSlot> cars){Snapshot out;for(const auto& slot:cars){const auto& c=slot.phys;
    out.insert(out.end(),std::begin(c.pos),std::end(c.pos));
    out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));out.insert(out.end(),std::begin(c.axis_y),std::end(c.axis_y));
    out.insert(out.end(),{c.f28,c.f68c,c.f68e,c.fwd_speed,c.rpm,c.lap,c.rank,c.course_sector,c.course_dist,int(slot.car_index)});
}return out;}
int main(int argc,char** argv){try{
    // Camera assertions below use only the explicitly injected keyboard trace.
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    ReplayViewControls views;check(!views.show_hud() && !views.car_view(),"Replay initial view");
    views.update(0x10);check(!views.show_hud(),"Replay direction changed mode");
    views.update(0x4000);check(views.show_hud() && !views.car_view(),"Replay course HUD transition");
    views.update(0xf000);check(views.show_hud() && views.car_view(),"Replay car transition");
    views.update(0x1000);check(!views.show_hud() && !views.car_view(),"Replay course cycle");
    std::array<signed char,6> ranks{6,1,3,2,4,5};
    check(cycle_replay_car(0,ranks,0x10)==5 && cycle_replay_car(0,ranks,0x40)==1,"Replay rank order or last-to-first wrap");
    check(cycle_replay_car(1,ranks,0x10)==0 && cycle_replay_car(0,ranks,0x50)==0,"Replay first-to-last wrap or simultaneous directions");
    check(argc==2 || argc==3,"Need data and optional capture path");Platform platform;SystemData system(argv[1]);auto request=resolve_race(system,{});
    std::vector<Snapshot> expected;std::optional<RaceReplay> saved;
    RaceOptions options;options.chase_view=0;options.fast=true;options.max_frames=360;options.opponent_seed=0x12345678;
    options.recorded=[&](RaceReplay replay){check(!saved,"Duplicate recording callback");saved=std::move(replay);};
    options.before_frame=[](unsigned f){
        if(f==1)key(SDL_SCANCODE_X,true);
        if(f==275)key(SDL_SCANCODE_LEFT,true);if(f==290)key(SDL_SCANCODE_LEFT,false);
        if(f==300)key(SDL_SCANCODE_RIGHT,true);if(f==308)key(SDL_SCANCODE_RIGHT,false);
        if(f==310 || f==320)key(SDL_SCANCODE_RETURN,true);if(f==311 || f==321)key(SDL_SCANCODE_RETURN,false);
        if(f==330){key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_Z,true);}if(f==345)key(SDL_SCANCODE_Z,false);
    };
    options.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){if(frame<310 || frame>320)expected.push_back(snapshot(cars));};
    check(run_race(platform,argv[1],request,options)==RaceAction::FrameLimit && saved.has_value(),"Missing race recording");
    check(saved->opponent_seed==0x12345678 && !saved->input.empty(),"Recording lost seed/input");
    unsigned played=0;RaceOptions replay;replay.chase_view=0;replay.fast=true;replay.max_frames=400;replay.replay=&*saved;
    replay.controllers=ControllerProfiles{};
    replay.opponent_seed=7; // A recording's seed overrides the caller's new-race seed.
    unsigned followed=0,changed=0,driver_frames=0;CourseView observed_view;
    replay.before_frame=[](unsigned f){if(f==2 || f==5)key(SDL_SCANCODE_UP,f==2);if(f==6 || f==7)key(SDL_SCANCODE_DOWN,f==6);
        if(f==10 || f==11 || f==12 || f==13 || f==24 || f==25)key(SDL_SCANCODE_X,f==10 || f==12 || f==24);
        if(f==14 || f==15)key(SDL_SCANCODE_UP,f==14);if(f==20 || f==21)key(SDL_SCANCODE_DOWN,f==20);
        if(f==8 || f==9 || f==16 || f==17)key(SDL_SCANCODE_E,f==8 || f==16);
        if(f==18 || f==19)key(SDL_SCANCODE_Q,f==18);
    };
    replay.observe_camera=[&](unsigned f,const CourseView& view,unsigned preset,bool in_car){observed_view=view;
        if(f>=12 && f<24){check(in_car==(f<16),"Replay driver preset did not switch");check(preset==(f<16?0:1),"Camera observer reported inactive driver's preset");}};
    replay.observe_replay_target=[&](unsigned f,unsigned target){followed=target;
        if(f>=2 && f<6){check(target!=0,"Replay ignored Up or repeated held input");++changed;}
        if(f>=14 && f<20){check(target!=0,"Replay car view did not switch to opponent");++changed;}
        if((f>=6 && f<14) || f>=20)check(target==0,"Replay Down did not return to original car");};
    replay.arcade_completed=[](const ArcadeRaceResult&){throw std::runtime_error("Replay altered records");};
    replay.recorded=[](RaceReplay){throw std::runtime_error("Replay overwrote recording");};
    replay.observe=[&](unsigned frame,const CarSlot&,const Image&){if(argc==3 && (frame==1 || frame==280 || frame==349)){
        std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/("replay-camera-"+std::to_string(frame)+".bmp"));}};
    replay.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){
        if(frame>=12 && frame<24){const auto& target=cars[followed];LongVector position;ShortVector angles;
            for(unsigned i=0;i<3;++i){position[i]=target.world_pos[i];angles[i]=target.world_rot[i];}
            DriverCamera expected_camera(frame<16?0:1,214,false);
            expected_camera.update(position,angles,target.phys.f28,0,0,30,frame==18,false);
            check(observed_view.position==expected_camera.view().position && observed_view.rotation==expected_camera.view().rotation,"Replay camera position/rear view does not follow selected entrant");
            check(observed_view.sector==target.phys.course_sector,"Replay driver view uses wrong visibility sector");++driver_frames;
        }
        check(played<expected.size(),"Replay produced extra physics frame");
        auto actual=snapshot(cars);if(actual!=expected[played])throw std::runtime_error("Race replay diverged at frame "+std::to_string(played+1));++played;};
    check(run_race(platform,argv[1],request,replay)==RaceAction::Back && played==expected.size(),"Replay did not terminate at recorded end");
    check(changed==10 && followed==0 && driver_frames==12,"Replay target-change/driver-view coverage");
    check(platform.queued_audio_frames()==0,"Replay audio retained on exit");
    auto wrong=request;wrong.selection.gear^=1;bool rejected=false;try{run_race(platform,argv[1],wrong,replay);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"Mismatched replay settings accepted");
    std::cout<<"PASS: "<<played<<" six-car replay physics frames match live positions, directions, engine speed, standings and track progress; pause omitted and seed retained\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
