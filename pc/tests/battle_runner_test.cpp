#include "battle_runner.hpp"
#include "race_music.hpp"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard input");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;
    std::array<SDL_JoystickID,2> ids;std::array<SDL_Joystick*,2> sticks;
    for(unsigned i=0;i<2;++i){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;
        desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name=i?"Battle second":"Battle first";
        ids[i]=SDL_AttachVirtualJoystick(&desc);check(ids[i]!=0,"Attach controller");sticks[i]=SDL_OpenJoystick(ids[i]);check(sticks[i]!=nullptr,"Open controller");}
    auto button=[&](unsigned p,SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(sticks[p],b,down),"Set controller");SDL_UpdateJoysticks();};
    platform.poll();check(platform.gamepad_count()==2,"Two controllers detected");
    check(platform.gamepad_id(0)==ids[0] && platform.gamepad_id(1)==ids[1],"Virtual controllers assigned to both player ports");
    std::array<ArcadeRaceSelection,2> selections;for(auto& p:selections)p.mode=2;selections[1].maker=1;
    BattleOptions options;options.fast=true;options.max_frames=340;
    Bytes music_state(0x6ce0,0);
    for(unsigned base:{0x6cc0u,0x6cd0u}){music_state[base+1]=10;for(unsigned i=0;i<10;++i)music_state[base+2+i]=static_cast<std::uint8_t>(i);}
    options.music_state=music_state;RaceMusic reference(argv[1]);reference.request(10,false);unsigned music_frames=0;
    options.observe_music=[&](unsigned frame,std::span<const std::int16_t> pcm){
        if(frame==241)reference.request(1,true);
        auto expected=frame>=290 && frame<300?std::vector<std::int16_t>(2940):reference.render(1470);
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Battle countdown/pause music mismatch");++music_frames;
        check(music_state[0x6cc0]==1 && music_state[0x6cd0]==0,"Battle shuffle state mismatch");
    };
    options.before_frame=[&](unsigned f){
        if(f==1){key(SDL_SCANCODE_X,true);button(1,SDL_GAMEPAD_BUTTON_SOUTH,true);}
        if(f==290 || f==291)button(1,SDL_GAMEPAD_BUTTON_START,f==290);
        if(f==300 || f==301)key(SDL_SCANCODE_RETURN,f==300);
        if(f==320 || f==321)button(1,SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,f==320);
    };
    unsigned elapsed=0,frames=0;std::array<LongVector,2> frozen{};std::uint64_t energy=0;
    options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){check(pcm.size()==2940,"30Hz audio cadence");for(auto sample:pcm)energy+=std::abs(int(sample));};
    std::filesystem::create_directories(argv[2]);
    options.observe=[&](unsigned f,const BattleRace& race,const Image& image,bool paused){frames=f;
        check(image.width==320 && image.height==240,"Native split screen dimensions");
        if(f==289){elapsed=race.timing().elapsed_ms();for(unsigned i=0;i<2;++i)frozen[i]=race.poses()[i].position;}
        if(f>=290 && f<=300){check(paused==(f<300),"Pause/resume state");check(elapsed==race.timing().elapsed_ms(),"Pause advanced race clock");
            for(unsigned i=0;i<2;++i)check(frozen[i]==race.poses()[i].position,"Pause moved a car");}
        if(f==301)check(race.timing().elapsed_ms()>elapsed,"Resume did not advance");
        if(f==289 || f==295 || f==340)platform.save_frame(std::filesystem::path(argv[2])/("battle-live-"+std::to_string(f)+".bmp"));
        if(f==340)for(auto& car:race.cars())check(std::abs(car.phys.fwd_speed)>0,"Independent SDL throttle missing");
    };
    check(run_battle_race(platform,argv[1],selections,options)==RaceAction::FrameLimit && frames==340,"Live race loop");
    check(energy>0 && platform.queued_audio_frames()==0,"Race sound/cleanup");
    check(music_frames==340 && platform.queued_music_frames()==0,"Battle music pump/cleanup");options.observe_music={};
    key(SDL_SCANCODE_X,false);button(1,SDL_GAMEPAD_BUTTON_SOUTH,false);
    options.observe={};options.before_frame=[&](unsigned f){
        if(f==2 || f==3)button(1,SDL_GAMEPAD_BUTTON_START,f==2);
        if(f==4 || f==5 || f==6 || f==7)button(1,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==4 || f==6); // past Options to Exit
        if(f==8)button(1,SDL_GAMEPAD_BUTTON_SOUTH,true);
    };
    check(run_battle_race(platform,argv[1],selections,options)==RaceAction::Back,"P2 pause exit");
    {   // Pause > Options (PC extension): the second row opens the graphics
        // page, which holds the race; closing the window there leaves both.
        button(1,SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
        unsigned last=0;std::thread quit;
        options.before_frame=[&](unsigned f){last=f;
            if(f==2 || f==3)button(1,SDL_GAMEPAD_BUTTON_START,f==2);
            if(f==4 || f==5)button(1,SDL_GAMEPAD_BUTTON_DPAD_DOWN,f==4);
            if(f==6){button(1,SDL_GAMEPAD_BUTTON_SOUTH,true);
                quit=std::thread([]{std::this_thread::sleep_for(std::chrono::milliseconds(500));SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);});}
        };
        auto action=run_battle_race(platform,argv[1],selections,options);if(quit.joinable())quit.join();
        button(1,SDL_GAMEPAD_BUTTON_SOUTH,false);platform.poll();
        if(!(action==RaceAction::Closed && last==6))std::cerr<<"action "<<int(action)<<" last "<<last<<'\n';
        check(action==RaceAction::Closed && last==6,"P2 pause Options did not open the graphics page");
    }
    options.before_frame=[](unsigned f){if(f==2){SDL_Event event{};event.type=SDL_EVENT_QUIT;SDL_PushEvent(&event);}};
    check(run_battle_race(platform,argv[1],selections,options)==RaceAction::Closed && platform.queued_audio_frames()==0,"Window close/cleanup");
    for(unsigned i=0;i<2;++i){SDL_CloseJoystick(sticks[i]);SDL_DetachVirtualJoystick(ids[i]);}
    std::cout<<"PASS: SDL two-player race, keyboard/gamepad throttle, native split HUD, pause freezes both cars/clock, resume, audio and exit\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
