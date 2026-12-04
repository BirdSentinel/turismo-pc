#include "race.hpp"
#include "ai_controls.hpp"
#include "driving_controls.hpp"
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};auto car=db.settings("tspnn",0);auto original=car;
    ChampionshipRace event{0,1,ChampionshipPhase::Qualifying};auto request=resolve_championship_race(system,db,car,event);
    RaceCourseAssets course(argv[1],request.course_id);DrivingLines lines(course);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Championship qualifying driver";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");
    auto button=[&](SDL_GamepadButton which,bool down){check(SDL_SetJoystickVirtualButton(joystick,which,down),"Set button");};
    auto axis=[&](int value){check(SDL_SetJoystickVirtualAxis(joystick,SDL_GAMEPAD_AXIS_LEFTX,static_cast<Sint16>(value)),"Set steering");};
    unsigned recovery=0,frames=0;int next_axis=0;bool accelerate=true,brake=false;std::optional<ChampionshipRaceResult> result;
    RaceOptions options;options.garage_settings=car;options.championship=event;options.fast=true;options.max_frames=6000;options.opponent_seed=12345;
    options.before_frame=[&](unsigned){button(SDL_GAMEPAD_BUTTON_SOUTH,accelerate);button(SDL_GAMEPAD_BUTTON_WEST,brake);axis(next_axis);SDL_UpdateJoysticks();};
    options.observe_cars=[](unsigned,std::span<const CarSlot> field){check(field.size()==1,"Qualifying must have one driving car");};
    options.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){frames=frame;check(image.width==320 && image.height==240,"Qualifying resolution");
        if(slot.phys.finished){accelerate=brake=false;next_axis=0;return;}
        check(slot.phys.state==0,"Qualifier used AI instead of player input");auto untouched=slot.phys;
        auto pilot=slot.phys;pilot.state=2;pilot.ai_recovery_state=static_cast<unsigned char>(recovery);
        apply_ai_input(pilot,lines,0,frame<241?int(270-frame):0,frame<241?0:int((frame-241)*100),2);recovery=pilot.ai_recovery_state;
        accelerate=pilot.throttle>1024;brake=pilot.f14>1024;int error=std::numeric_limits<int>::max();next_axis=0;
        for(unsigned sample=0;sample<=128;++sample){int value=int(sample*255/128)*256-32768+128;turismo::PadState input{};input.analog_steering=true;input.left_x=std::abs(value)<4096?128:std::uint8_t((value+32768)>>8);
            auto probe=slot.phys;apply_driving_input(probe,driving_input(input));int candidate=std::abs(int(probe.steer_angle)-pilot.steer_angle);if(candidate<error){error=candidate;next_axis=value;}}
        check(std::memcmp(&untouched,&slot.phys,sizeof(untouched))==0,"Planner changed live car");
    };
    options.championship_completed=[&](const ChampionshipRaceResult& completed){check(!result,"Duplicate qualifying completion");result=completed;};
    check(run_race(platform,argv[1],request,options)==RaceAction::Back && result && result->qualifying,"Qualifying did not finish naturally");
    check(result->lap_times.size()==1 && result->total_ms==result->lap_times[0] && result->best_lap_ms==result->total_ms,"Qualifying lap count/timing");
    auto expected=championship_qualifying(championship_definition(system,0).rounds[1].qualifying_time_ms,result->total_ms,12345);
    check(expected.times==result->qualifying->times && expected.player_rank==result->rank,"Qualifying result/rank mismatch");
    button(SDL_GAMEPAD_BUTTON_SOUTH,false);button(SDL_GAMEPAD_BUTTON_WEST,false);axis(0);SDL_UpdateJoysticks();platform.poll();
    auto lineup=select_championship_opponents(system,0,request.car_id,request.selection.color,12345);
    RaceOptions final;final.garage_settings=car;final.championship=ChampionshipRace{0,1,ChampionshipPhase::Final,result->rank};final.opponent_seed=12345;final.fast=true;final.max_frames=340;
    final.championship->entrant_slots=championship_grid_slots(result->qualifying->order);
    final.before_frame=[&](unsigned f){if(f==1){button(SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();}};
    unsigned final_frames=0;
    final.observe_cars=[&](unsigned f,std::span<const CarSlot> field){++final_frames;check(field.size()==6,"Final field count");
        if(f==1)check(field[0].phys.rank==result->rank+1,"Qualified player grid rank lost");
        for(unsigned i=1;i<6;++i){check(field[i].car_index==lineup[final.championship->entrant_slots[i]-1].car_id,"Final opponent qualifying order lost");
            if(f==1)check(field[i].phys.rank==i+(i-1>=result->rank?1:0),"Final opponent grid rank lost");}};
    check(run_race(platform,argv[1],request,final)==RaceAction::FrameLimit && final_frames==340,"Qualified final failed");
    check(car==original && platform.queued_audio_frames()==0,"Qualifying/final changed garage or retained audio");
    SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach controller");
    std::cout<<"PASS: one-lap SDL qualifying completed in "<<result->total_ms<<" ms ("<<frames<<" frames), rank "<<result->rank+1<<" handed to live six-car final\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
