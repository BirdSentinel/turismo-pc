#include "speed_test_session.hpp"
#include "ai_controls.hpp"
#include "driving_controls.hpp"
#include "save_game.hpp"
#include "record_drawing.hpp"
#include <cstring>
#include <iostream>
#include <limits>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};std::filesystem::create_directories(argv[2]);
    RaceCourseAssets course(argv[1],system.course_index("maxspeed"));DrivingLines lines(course);
    Bytes state(46048);SimulationState game(state);game.enter();check(game.grant_prize_car(system,db,"tspnn",0),"Grant Supra");game.select_car(0,&db);auto initial=state;
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Maximum speed complete driver";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(device);check(joystick,"Open controller");
    auto button=[&](SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(joystick,b,down),"Set controller button");};
    auto axis=[&](int value){check(SDL_SetJoystickVirtualAxis(joystick,SDL_GAMEPAD_AXIS_LEFTX,Sint16(value)),"Set steering");};
    auto release=[&]{for(unsigned b=0;b<SDL_GAMEPAD_BUTTON_COUNT;++b)button(SDL_GamepadButton(b),false);axis(0);SDL_UpdateJoysticks();};
    SpeedTestSessionOptions options;options.race.fast=options.result.fast=options.menu.fast=options.browser.fast=options.playback.fast=true;
    options.race.max_frames=12000;options.result.max_frames=125;options.menu.max_frames=20;options.browser.max_frames=8;options.playback.max_frames=12000;
    options.replay_directory=std::filesystem::path(argv[2])/("maximum-"+std::to_string(SDL_GetTicksNS()));
    unsigned finished=0,last=0,maximum=0,recovery=0,menus=0,names=0,played=0;int next_axis=0;bool accelerate=true,brake=false;
    std::optional<SpeedTestResult> result;std::optional<RaceReplay> recording;Bytes before_replay;
    auto snapshot=[](const CarSlot& slot){auto& c=slot.phys;std::vector<int> out(std::begin(c.pos),std::end(c.pos));out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));out.insert(out.end(),{c.rpm,c.course_dist,c.finished,int(slot.finish_time),int(c.travel)});return out;};std::vector<std::vector<int>> frames;
    options.race.before_frame=[&](unsigned){button(SDL_GAMEPAD_BUTTON_SOUTH,accelerate);button(SDL_GAMEPAD_BUTTON_WEST,brake);axis(next_axis);SDL_UpdateJoysticks();};
    options.race.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){last=frame;frames.push_back(snapshot(slot));check(image.width==320 && image.height==240,"Native race resolution");
        if(frame%1000==0)std::cout<<"frame "<<frame<<" lap "<<slot.phys.lap<<" distance "<<slot.phys.course_dist<<" peak "<<maximum<<std::endl;
        if(slot.phys.finished){if(!finished)finished=frame;accelerate=brake=false;next_axis=0;if(frame==finished+1)platform.save_frame(std::filesystem::path(argv[2])/"maximum-complete.bmp");return;}
        maximum=std::max(maximum,unsigned(std::max<int>(0,slot.phys.speedometer)));
        check(slot.phys.state==0,"Live player bypassed input");auto untouched=slot.phys;auto pilot=slot.phys;pilot.state=2;pilot.ai_recovery_state=static_cast<unsigned char>(recovery);
        apply_ai_input(pilot,lines,0,frame<241?int(270-frame):0,frame<241?0:int((frame-241)*100),2);recovery=pilot.ai_recovery_state;
        accelerate=pilot.throttle>1024;brake=pilot.f14>1024;int error=std::numeric_limits<int>::max();next_axis=0;
        for(unsigned sample=0;sample<=128;++sample){int value=int(sample*255/128)*256-32768+128;turismo::PadState input{};input.analog_steering=true;input.left_x=std::abs(value)<4096?128:std::uint8_t((value+32768)>>8);
            auto probe=slot.phys;apply_driving_input(probe,driving_input(input));int candidate=std::abs(int(probe.steer_angle)-pilot.steer_angle);if(candidate<error){error=candidate;next_axis=value;}}
        check(std::memcmp(&untouched,&slot.phys,sizeof(untouched))==0,"Driver changed live physics");};
    options.race.speed_test_completed=[&](const SpeedTestResult& value){check(!result && value.kind==2 && value.max_speed==maximum && maximum>100 && value.time_ms>30000,"Invalid maximum-speed finish");result=value;release();};
    options.race.recorded=[&](RaceReplay value){check(!recording,"Duplicate recording");recording=std::move(value);};
    options.result.before_frame=[&](unsigned f){release();if(f==110)button(SDL_GAMEPAD_BUTTON_SOUTH,true);if(f==115)button(SDL_GAMEPAD_BUTTON_START,true);SDL_UpdateJoysticks();};
    options.result.observe=[&](unsigned f,const ResultMenu& menu,const Image&){check(menu.mode==3 && menu.rank==0,"Wrong max-speed result mode/rank");if(f==105)platform.save_frame(std::filesystem::path(argv[2])/"maximum-result.bmp");};
    options.result.name_entered=[&](std::string_view){++names;};
    options.menu.before_frame=[&](unsigned f){release();if(f==1){++menus;if(menus==1)before_replay=state;}
        if(menus==1 && f==3)button(SDL_GAMEPAD_BUTTON_SOUTH,true);
        if(menus==2){if(f==1 || f==3 || f==5)button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,true);if(f==7)button(SDL_GAMEPAD_BUTTON_SOUTH,true);}
        if(menus==3 && f==3)button(SDL_GAMEPAD_BUTTON_NORTH,true);SDL_UpdateJoysticks();};
    options.playback.before_frame=[&](unsigned){release();};
    options.playback.observe=[&](unsigned,const CarSlot& slot,const Image&){check(state==before_replay && played<frames.size() && snapshot(slot)==frames[played],"Full max-speed replay diverged or mutated save");++played;};
    options.browser.before_frame=[&](unsigned f){release();if(f==3)button(SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();};
    check(run_speed_test_session(platform,argv[1],game,2,options)==RaceAction::Back,"Maximum-speed session did not finish");
    check(result && finished && last==finished+90 && names==1 && menus==3 && played==frames.size(),"Missing full maximum-speed flow");
    auto table=game.speed_records().table(2);RecordEntry best{};std::memcpy(&best,table.data(),sizeof(best));check(unsigned(best.time)==maximum && best.id==system.car_index("tspnn"),"Maximum speed record not awarded");
    auto saved=read_replay_file(options.replay_directory/"Replay 0001.gtr",system);check(recording && pack_replay_file(saved,system)==pack_replay_file(*recording,system) && saved.total_ms==result->time_ms,"Complete replay save mismatch");
    Bytes reloaded(46048);unpack_game_save(reloaded,pack_game_save(state));auto restored=SpeedTestRecords(reloaded).table(2);check(std::equal(restored.begin(),restored.end(),table.begin()),"Maximum-speed record lost on save");
    check(game.day()==1 && game.credits()==10000 && game.car_count()==1 && platform.queued_audio_frames()==0,"Unexpected session side effects");
    release();SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(device),"Detach controller");platform.poll();
    std::cout<<"PASS: maximum speed "<<maximum<<" mph, finish "<<result->time_ms<<" ms, "<<played<<" exact replay frames, result/name/record and file persistence\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
