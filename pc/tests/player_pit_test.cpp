#include "race.hpp"
#include "ai_controls.hpp"
#include "replay_file.hpp"
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace turismo;
extern "C" {extern int g_gtmain_tire_temp_cold_min;}
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
std::vector<int> snapshot(std::span<const CarSlot> cars){std::vector<int> result;
    for(const auto& slot:cars){const auto& c=slot.phys;
        result.insert(result.end(),std::begin(c.pos),std::end(c.pos));
        result.insert(result.end(),{c.course_dist,c.course_sector,c.lap,c.rank,c.fwd_speed,c.side_speed,c.rpm,c.steer_angle,c.drive_mode,c.timer_0c,c.flags_3a});
        for(const auto& wheel:c.w)result.insert(result.end(),{wheel.temperature,wheel.grip,wheel.heat});
    }return result;
}
int main(int argc,char** argv){try{
    check(argc==3 || argc==4,"Need data/output and optional endurance series");
    bool endurance=argc==4;unsigned series=endurance?unsigned(std::stoul(argv[3])):19;
    check(series>=19 && series<=21,"Invalid endurance series");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase database(argv[1]);auto car=database.settings("tspnn",0);
    ChampionshipRace event{series,0,ChampionshipPhase::Final,5};auto request=resolve_championship_race(system,database,car,event);
    auto lap_limit=championship_definition(system,series).laps;
    RaceCourseAssets course(argv[1],request.course_id);DrivingLines lines(course);std::filesystem::create_directories(argv[2]);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Player pit driver";
    auto id=SDL_AttachVirtualJoystick(&desc);check(id,"Attach driver");platform.poll();auto* stick=SDL_OpenJoystick(id);check(stick && platform.gamepad_id()==id,"Select driver");
    bool accelerate=true,brake=false,reverse=false,done=false;int steer=0,recovery=0,previous_mode=-1;unsigned began=0,ended=0,reset=0,entered=0,frames=0;
    RaceOptions options;options.fast=true;options.max_frames=endurance?400000:10000;options.garage_settings=car;options.championship=event;options.opponent_seed=0x12345678;
    std::optional<ChampionshipRaceResult> completed;unsigned service_frame=0,services=0,last_lap=0;
    options.championship_completed=[&](const ChampionshipRaceResult& result){check(endurance && !completed,"Unexpected endurance result");completed=result;};
    std::optional<RaceReplay> recording;std::vector<std::vector<int>> expected;
    if(!endurance)options.recorded=[&](RaceReplay value){check(!recording,"Duplicate pit recording");recording=std::move(value);};
    options.observe_cars=[&](unsigned,std::span<const CarSlot> cars){
        check(cars.size()==6,"Endurance field lost entrants");
        if(!endurance)expected.push_back(snapshot(cars));
        unsigned ranks=0;for(const auto& slot:cars){check(slot.phys.rank>=1 && slot.phys.rank<=6,"Invalid live endurance rank");ranks|=1u<<slot.phys.rank;}
        check(ranks==126,"Duplicate live endurance ranks");
    };
    options.before_frame=[&](unsigned){
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_SOUTH,accelerate);SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_WEST,brake);
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_NORTH,reverse);
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_BACK,done && !endurance);SDL_SetJoystickVirtualAxis(stick,SDL_GAMEPAD_AXIS_LEFTX,Sint16(steer));SDL_UpdateJoysticks();
    };
    options.observe=[&](unsigned frame,const CarSlot& slot,const Image&){
        frames=frame;const auto& live=slot.phys;check(live.finished || live.state==0,"Player no longer input-controlled");
        if(endurance && unsigned(live.lap)!=last_lap){last_lap=live.lap;std::cout<<"completed lap "<<last_lap<<" at frame "<<frame<<std::endl;}
        if(live.timer_0c==150 && !service_frame)service_frame=frame;
        if(service_frame && live.timer_0c==30)for(const auto& wheel:live.w)check(wheel.temperature==g_gtmain_tire_temp_cold_min,"Repeated pit service did not replace tires");
        if(service_frame && !live.timer_0c){check(frame-service_frame==150,"Repeated pit service duration changed");service_frame=0;++services;}
        if(endurance && live.finished){accelerate=(frame%30)==0;brake=reverse=false;steer=0;return;}
        if(live.drive_mode!=previous_mode){std::cout<<"frame "<<frame<<" mode "<<int(live.drive_mode)<<" distance "<<live.course_dist<<" speed "<<live.fwd_speed<<std::endl;previous_mode=live.drive_mode;}
        if(frame%1000==0)std::cout<<"progress "<<frame<<" lap "<<live.lap<<" distance "<<live.course_dist<<" speed "<<live.fwd_speed<<std::endl;
        if(live.drive_mode==2 && !entered)entered=frame;
        if(live.timer_0c==150 && !began){began=frame;platform.save_frame(std::filesystem::path(argv[2])/"player-pit-service.bmp");}
        if(began && !reset && live.timer_0c==30){reset=frame;for(const auto& wheel:live.w)check(wheel.temperature==g_gtmain_tire_temp_cold_min,"Player pit did not replace tires");}
        if(began && !ended && !live.timer_0c)ended=frame;
        if(ended && !done && live.drive_mode==0 && !(live.flags_3a&16) && live.fwd_speed>10000){done=true;platform.save_frame(std::filesystem::path(argv[2])/"player-pit-exit.bmp");}
        if(live.drive_mode!=0){accelerate=brake=reverse=false;steer=0;return;}
        auto untouched=live,pilot=live;pilot.state=2;pilot.ai_recovery_state=recovery;
        // Follow the supplied pit approach line using controls only. This
        // modifies a private pilot copy, never the live player's state.
        // The pit line is only an approach/exit route. Following it from
        // the grid steers back into the exit instead of around the circuit.
        if(live.lap>=1 && live.course_dist>=lines.waypoint(4,0)[5])lines.set_car_line(pilot,3);
        auto controls=apply_ai_input(pilot,lines,0,frame<241?int(270-frame):0,frame<241?0:int((frame-241)*100),lap_limit);recovery=pilot.ai_recovery_state;
        reverse=controls[0]!=0;
        accelerate=pilot.throttle>1024;brake=pilot.f14>1024;int error=std::numeric_limits<int>::max();steer=0;
        for(unsigned sample=0;sample<=128;++sample){int value=int(sample*255/128)*256-32768+128;turismo::PadState input{};input.analog_steering=true;input.left_x=std::abs(value)<4096?128:std::uint8_t((value+32768)>>8);
            auto probe=live;apply_driving_input(probe,driving_input(input));int candidate=std::abs(int(probe.steer_angle)-pilot.steer_angle);if(candidate<error){error=candidate;steer=value;}}
        check(std::memcmp(&untouched,&live,sizeof(live))==0,"Pilot changed live car");
    };
    auto result=run_race(platform,argv[1],request,options);
    check(result==RaceAction::Back && entered && began && reset-began==120 && ended-began==150 && done,"Player pit approach/service/rejoin incomplete");
    check(platform.queued_audio_frames()==0,"Pit run leaked audio");
    if(endurance){
        check(completed && completed->series==series && completed->round==0 && completed->rank<6,"Missing full endurance result");
        check(completed->lap_times.size()==lap_limit && completed->total_ms>0 && completed->best_lap_ms>0,"Endurance lap/result timing incomplete");
        unsigned order=0;for(auto entrant:completed->finish_order){check(entrant>=0 && entrant<6,"Invalid finish entrant");order|=1u<<entrant;}
        check(order==63 && services>0 && !service_frame,"Incomplete endurance finish/service");
        check(platform.queued_music_frames()==0,"Endurance music leaked");
        platform.save_frame(std::filesystem::path(argv[2])/"endurance-finish.bmp");
        SDL_CloseJoystick(stick);SDL_DetachVirtualJoystick(id);
        std::cout<<"PASS: full rendered endurance series "<<series<<", "<<lap_limit<<" laps, "<<frames<<" SDL input/audio/rendered frames, "<<services<<" pit services, result "<<completed->total_ms<<" ms\n";
        return 0;
    }
    check(recording.has_value(),"Missing pit replay");
    auto file=std::filesystem::path(argv[2])/"player-pit.gtr";
    write_replay_file(file,*recording,system);auto saved=read_replay_file(file,system);
    check(pack_replay_file(saved,system)==pack_replay_file(*recording,system),"Pit replay file changed recording");
    for(unsigned button=0;button<SDL_GAMEPAD_BUTTON_COUNT;++button)SDL_SetJoystickVirtualButton(stick,button,false);
    SDL_SetJoystickVirtualAxis(stick,SDL_GAMEPAD_AXIS_LEFTX,0);SDL_UpdateJoysticks();platform.poll();
    unsigned played=0;RaceOptions playback;playback.fast=true;playback.max_frames=10000;playback.replay=&saved;
    playback.observe_cars=[&](unsigned,std::span<const CarSlot> cars){
        check(played<expected.size() && snapshot(cars)==expected[played],"Pit replay physics diverged");++played;
        if(played%1000==0)std::cout<<"replay "<<played<<std::endl;
    };
    check(run_race(platform,argv[1],request,playback)==RaceAction::Back && played==expected.size(),"Pit replay did not finish at recorded end");
    check(platform.queued_audio_frames()==0,"Pit replay leaked audio");SDL_CloseJoystick(stick);SDL_DetachVirtualJoystick(id);
    std::cout<<"PASS: SDL-driven player pit entry, 150-frame service, cold tire reset and rejoin in "<<frames<<" rendered frames; "<<played<<" six-car replay frames match after file roundtrip\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}

