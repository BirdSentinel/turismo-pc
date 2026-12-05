// Drives one multi-round championship final to the end and saves frames of the
// original standings pages (championship_draw phases 11..13) over the live race.
// Usage: turismo-championship-result-capture DATA OUTDIR [series]
#include "race.hpp"
#include "ai_controls.hpp"
#include "driving_controls.hpp"
#include "race_assets.hpp"
#include "driving_lines.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3 || argc==4,"Usage: turismo-championship-result-capture DATA OUTDIR [series]");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    std::filesystem::path data=argv[1],out=argv[2];std::filesystem::create_directories(out);
    const unsigned series=argc==4?std::stoul(argv[3]):0;
    Platform platform;SystemData system(data);CarDatabase db{data};auto car=db.settings("tspnn",0);
    auto definition=championship_definition(system,series);check(definition.rounds.size()>1,"Series needs several rounds");
    ChampionshipRace event{series,0};auto request=resolve_championship_race(system,db,car,event);
    auto stage=championship_stage(definition,0,ChampionshipPhase::Final);
    RaceCourseAssets course(data,request.course_id);DrivingLines lines(course);
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Championship result driver";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(device);check(joystick!=nullptr,"Open controller");
    auto button=[&](SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(joystick,b,down),"Set button");};
    bool accelerate=true,brake=false,reverse=false,finished=false;int next_axis=0;unsigned recovery=0,finished_frames=0,saved=0;
    RaceOptions options;options.garage_settings=car;options.championship=event;options.fast=true;options.max_frames=20000;options.opponent_seed=12345;
    options.championship_points=std::array<std::uint16_t,6>{12,9,6,3,2,1};
    std::optional<ChampionshipRaceResult> result;options.championship_completed=[&](const ChampionshipRaceResult& r){result=r;};
    // Confirm each page, then Right (REPLAY -> NEXT) and confirm on the footer.
    options.before_frame=[&](unsigned f){
        if(finished){++finished_frames;button(SDL_GAMEPAD_BUTTON_SOUTH,finished_frames>600 && f%4==0);button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT,finished_frames>600 && f%4==2);
            check(SDL_SetJoystickVirtualAxis(joystick,SDL_GAMEPAD_AXIS_LEFTX,0),"Axis");SDL_UpdateJoysticks();return;}
        button(SDL_GAMEPAD_BUTTON_SOUTH,accelerate);button(SDL_GAMEPAD_BUTTON_WEST,brake);button(SDL_GAMEPAD_BUTTON_NORTH,reverse);
        check(SDL_SetJoystickVirtualAxis(joystick,SDL_GAMEPAD_AXIS_LEFTX,static_cast<Sint16>(next_axis)),"Axis");SDL_UpdateJoysticks();};
    options.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){
        if(finished){if(finished_frames%20==0 || finished_frames>=690){platform.present(image);platform.save_frame(out/("result-"+std::to_string(finished_frames)+".bmp"));++saved;}return;}
        if(slot.phys.finished){finished=true;accelerate=brake=reverse=false;next_axis=0;return;}
        // AI pilot on a private copy, forwarded as controller input
        // (same driver as championship_complete_test).
        auto pilot=slot.phys;pilot.state=2;pilot.ai_recovery_state=static_cast<unsigned char>(recovery);
        const auto controls=apply_ai_input(pilot,lines,0,frame<241?int(270-frame):0,frame<241?0:int((frame-241)*100),int(stage.laps));
        recovery=pilot.ai_recovery_state;reverse=controls[0]!=0;accelerate=pilot.throttle>1024;brake=pilot.f14>1024;
        int error=std::numeric_limits<int>::max();next_axis=0;
        for(unsigned sample=0;sample<=128;++sample){int value=int(sample*255/128)*256-32768+128;turismo::PadState input{};if(reverse)input.buttons|=Triangle;input.analog_steering=true;input.left_x=std::abs(value)<4096?128:std::uint8_t((value+32768)>>8);
            auto probe=slot.phys;apply_driving_input(probe,driving_input(input));int candidate=std::abs(int(probe.steer_angle)-pilot.steer_angle);if(candidate<error){error=candidate;next_axis=value;}}
    };
    // Finish-audio trace: field speed/rpm and race-audio RMS every second.
    const bool trace=std::getenv("TURISMO_FINISH_AUDIO_TRACE")!=nullptr;
    double energy=0;unsigned samples=0;
    if(trace){
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){for(auto v:pcm){energy+=double(v)*v;++samples;}};
        options.observe_cars=[&](unsigned frame,std::span<const CarSlot> field){
            if(frame%30)return;std::cout<<"frame "<<frame<<(finished?" finished+":" racing ")<<finished_frames<<" rms "<<int(samples?std::sqrt(energy/samples):0)<<" |";
            for(const auto& c:field)std::cout<<' '<<c.phys.speedometer<<"kmh/"<<c.phys.rpm<<"rpm"<<(c.phys.finished?"*":"");
            std::cout<<'\n';energy=0;samples=0;};
    }
    auto action=run_race(platform,data,request,options);
    SDL_CloseJoystick(joystick);SDL_DetachVirtualJoystick(device);
    check(action==RaceAction::Back && result && !result->replay,"Final did not end through the standings footer NEXT");
    std::cout<<"Captured "<<saved<<" standings frames to "<<out.string()<<" ("<<finished_frames<<" frames after the finish)\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
