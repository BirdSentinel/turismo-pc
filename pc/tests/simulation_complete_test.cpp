#include "simulation_time_trial.hpp"
#include "free_run_records.hpp"
#include "save_game.hpp"
#include "ai_controls.hpp"
#include "driving_controls.hpp"
#include "simulation_state.hpp"
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");Platform platform;SystemData system(argv[1]);CarDatabase database{std::filesystem::path(argv[1])};
    auto car=database.settings("tspnn",0);unsigned template_id=0;
    for(unsigned id=1;id<=database.row_count(0);++id)if(std::equal(car.begin(),car.end(),database.row(0,id).begin())){template_id=id;break;}
    check(template_id!=0,"Missing garage purchase fixture");Bytes state(46048);SimulationState garage(state);garage.enter();
    check(garage.buy_car(database,template_id,0,100)==CarPurchase::SelectedFirstCar,"Garage purchase fixture failed");car=garage.car(0);
    check(car[93]==0,"Fixture is not automatic");auto request=resolve_simulation_time_trial(system,database,car,0);
    RaceCourseAssets course(argv[1],request.course_id);DrivingLines lines(course);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Turismo complete-race test driver";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(id);check(joystick!=nullptr,"Open controller");
    auto button=[&](SDL_GamepadButton which,bool down){check(SDL_SetJoystickVirtualButton(joystick,which,down),"Set controller button");};
    auto axis=[&](int value){check(SDL_SetJoystickVirtualAxis(joystick,SDL_GAMEPAD_AXIS_LEFTX,static_cast<Sint16>(value)),"Set steering axis");};
    auto release=[&]{button(SDL_GAMEPAD_BUTTON_SOUTH,false);button(SDL_GAMEPAD_BUTTON_WEST,false);button(SDL_GAMEPAD_BUTTON_NORTH,false);button(SDL_GAMEPAD_BUTTON_START,false);button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,false);axis(0);SDL_UpdateJoysticks();};
    auto before=state;std::string name="SDLDRIVER";std::copy(name.begin(),name.end(),state.begin()+free_run_name_offset);
    std::filesystem::create_directories(argv[2]);unsigned menus=0,frames=0,completions=0,names=0,finished_frame=0,recovery=0,steering_frames=0;TimeAttackResult completed;
    int next_axis=0;bool accelerate=true,brake=false;
    unsigned attempts=0,recordings=0,ghost_frames=0;std::vector<std::vector<int>> reference;
    auto snapshot=[](const CarSlot& slot){const auto& p=slot.phys;std::vector<int> out;
        out.insert(out.end(),std::begin(p.pos),std::end(p.pos));out.insert(out.end(),std::begin(p.axis_x),std::end(p.axis_x));out.insert(out.end(),std::begin(p.axis_y),std::end(p.axis_y));
        out.insert(out.end(),{p.fwd_speed,p.rpm,p.lap,p.rank,p.course_sector,p.course_dist,int(slot.car_index)});return out;};
    SimulationTimeTrialOptions options;options.state=state;options.menu.fast=true;options.menu.max_frames=10;options.race.fast=true;options.race.max_frames=12000;options.result.fast=true;options.result.max_frames=170;
    options.menu.before_frame=[&](unsigned frame){if(frame==1){++menus;release();}
        if(menus==2 || menus==3){if(frame==3 || frame==4)button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,frame==3);if(frame==5)button(SDL_GAMEPAD_BUTTON_SOUTH,true);}
        else if(frame==3)button(menus==1?SDL_GAMEPAD_BUTTON_SOUTH:SDL_GAMEPAD_BUTTON_NORTH,true);SDL_UpdateJoysticks();};
    options.race.before_frame=[&](unsigned frame){if(frame==1){++attempts;release();}
        if(attempts==1){button(SDL_GAMEPAD_BUTTON_SOUTH,accelerate);button(SDL_GAMEPAD_BUTTON_WEST,brake);axis(next_axis);}
        else {if(frame==345 || frame==346)button(SDL_GAMEPAD_BUTTON_START,frame==345);
            if(frame>=347 && frame<=350)button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,(frame&1)!=0);
            if(frame==351)button(SDL_GAMEPAD_BUTTON_SOUTH,true);}
        SDL_UpdateJoysticks();};
    options.race.recorded=[&](RaceReplay replay){++recordings;check(replay.garage_settings==car,"Auto ghost lost garage settings");
        check(replay.total_ms==(recordings==1?completed.total_ms:0),"Incomplete retry marked as complete");};
    options.race.observe_ghost=[&](unsigned frame,const CarSlot& slot,bool active){
        check(attempts>1 && active,"Completed ghost missing on retry");
        check(snapshot(slot)==reference.at(std::min(frame,344u)-1),"Auto ghost diverged or incomplete retry replaced it");++ghost_frames;};
    options.race.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){
        check(image.width==320 && image.height==240,"Race resolution");if(attempts>1)return;
        frames=frame;if(frame<=344)reference.push_back(snapshot(slot));
        if(frame%1000==0)std::cout<<"frame "<<frame<<" lap "<<slot.phys.lap<<" distance "<<slot.phys.course_dist<<" speed "<<slot.phys.fwd_speed<<std::endl;
        if(slot.phys.finished){if(!finished_frame){finished_frame=frame;platform.save_frame(std::filesystem::path(argv[2])/"simulation-finish.bmp");}accelerate=brake=false;next_axis=0;return;}
        check(slot.phys.state==0,"Player switched to AI control before finish");auto untouched=slot.phys;
        // The original AI plans on a private copy only. Its desired steering is
        // converted to SDL stick input; the live car always uses player controls.
        auto pilot=slot.phys;pilot.state=2;pilot.ai_recovery_state=static_cast<unsigned char>(recovery);
        apply_ai_input(pilot,lines,0,frame<241?int(270-frame):0,frame<241?0:int((frame-241)*100),2);recovery=pilot.ai_recovery_state;
        accelerate=pilot.throttle>1024;brake=pilot.f14>1024;
        int error=std::numeric_limits<int>::max();next_axis=0;
        for(unsigned sample=0;sample<=128;++sample){int value=int(sample*255/128)*256-32768+128;turismo::PadState input{};input.analog_steering=true;input.left_x=std::abs(value)<4096?128:std::uint8_t((value+32768)>>8);
            auto probe=slot.phys;apply_driving_input(probe,driving_input(input));int candidate=std::abs(int(probe.steer_angle)-pilot.steer_angle);
            if(candidate<error){error=candidate;next_axis=value;}
        }
        if(next_axis && std::abs(next_axis)>=4096)++steering_frames;
        check(std::memcmp(&untouched,&slot.phys,sizeof(untouched))==0,"Test driver mutated live physics");
    };
    options.race.simulation_completed=[&](const TimeAttackResult& result){check(++completions==1,"Duplicate completion");completed=result;release();};
    options.result.before_frame=[&](unsigned frame){if(frame==1)release();if(frame==140)button(SDL_GAMEPAD_BUTTON_SOUTH,true);if(frame==141)button(SDL_GAMEPAD_BUTTON_SOUTH,false);if(frame==150)button(SDL_GAMEPAD_BUTTON_START,true);SDL_UpdateJoysticks();};
    options.result.name_entered=[&](std::string_view value){check(value==name,"Remembered name lost");++names;};
    options.result.observe=[&](unsigned frame,const ResultMenu&,const Image&){if(frame==135)platform.save_frame(std::filesystem::path(argv[2])/"simulation-complete-results.bmp");};
    auto action=run_simulation_time_trial(platform,argv[1],0,car,options);release();
    check(action==RaceAction::Back && menus==4 && attempts==3 && recordings==3 && ghost_frames==700 && completions==1 && names==1 && finished_frame>241 && steering_frames>100,"Complete Simulation lifecycle failed");
    check(completed.lap_times.size()==2 && completed.lap_times[0]>10000 && completed.lap_times[1]>10000,"Invalid completed lap times");
    auto best=FreeRunRecords(state).course(0);check(best[0].time==completed.best_lap_ms && best[1].time==completed.total_ms,"Finished records not stored");
    auto path=std::filesystem::path(argv[2])/"simulation-complete.sav";write_game_save(path,state);Bytes restored(46048);check(load_game_save(path,restored),"Reload completed save");
    check(FreeRunRecords(restored).course(0)[1].time==completed.total_ms && std::string(reinterpret_cast<char*>(restored.data()+free_run_records_offset))==name,"Finished record/name not saved");
    SimulationState loaded(restored);check(loaded.current_car()==0 && loaded.car_count()==1 && loaded.car(0)==car && loaded.credits()==garage.credits(),"Completed save changed the garage car/credits");
    check(std::equal(state.begin(),state.begin()+free_run_records_offset,before.begin()),"Time Trial changed unrelated save data");
    check(platform.queued_audio_frames()==0,"Session retained audio");SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(id),"Detach controller");
    std::cout<<"PASS: SDL-driven native Simulation finish, "<<frames<<" frames, total "<<completed.total_ms<<" ms; results/name/save/reload; auto ghost matches 700 retry frames and survives incomplete retry\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
