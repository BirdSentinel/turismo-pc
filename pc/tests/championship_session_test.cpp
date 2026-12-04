#include "championship_session.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
SDL_Joystick* controller=nullptr;
void key(SDL_Scancode code,bool down){
    if(controller){SDL_GamepadButton button=SDL_GAMEPAD_BUTTON_INVALID;
        switch(code){case SDL_SCANCODE_X:button=SDL_GAMEPAD_BUTTON_SOUTH;break;case SDL_SCANCODE_V:button=SDL_GAMEPAD_BUTTON_NORTH;break;
        case SDL_SCANCODE_LEFT:button=SDL_GAMEPAD_BUTTON_DPAD_LEFT;break;case SDL_SCANCODE_BACKSPACE:button=SDL_GAMEPAD_BUTTON_BACK;break;
        case SDL_SCANCODE_RETURN:button=SDL_GAMEPAD_BUTTON_START;break;case SDL_SCANCODE_DOWN:button=SDL_GAMEPAD_BUTTON_DPAD_DOWN;break;default:break;}
        check(button!=SDL_GAMEPAD_BUTTON_INVALID && SDL_SetJoystickVirtualButton(controller,button,down),"Inject session controller");SDL_UpdateJoysticks();return;}
    SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Inject session key");}
void release(){for(auto code:{SDL_SCANCODE_X,SDL_SCANCODE_V,SDL_SCANCODE_LEFT,SDL_SCANCODE_BACKSPACE,SDL_SCANCODE_RETURN,SDL_SCANCODE_DOWN})key(code,false);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;CarDatabase db{std::filesystem::path(argv[1])};
    auto supra=db.settings("tspnn",0);unsigned template_id=0;
    for(unsigned i=1;i<=db.row_count(0);++i){auto row=db.row(0,i);if(row[0]==supra[0] && (row[1]&15)==(supra[1]&15)){template_id=i;break;}}
    check(template_id!=0,"Missing session car fixture");
    unsigned total_frames=0;
    for(unsigned route=0;route<6;++route){
        SDL_JoystickID device=0;
        if(route==5){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
            desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Championship skip controller";
            device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach session controller");platform.poll();controller=SDL_OpenJoystick(device);check(controller!=nullptr,"Open session controller");}
        Bytes state(46048);SimulationState game(state);game.enter();game.buy_car(db,template_id,0,100);
        auto original=game.car(0);auto credits=game.credits(),day=game.day();std::vector<ChampionshipStep> stages;unsigned race_frames=0;
        ChampionshipStep step=ChampionshipStep::QualifyingPit;
        ChampionshipSessionOptions options;options.pit.menu.fast=true;options.pit.menu.max_frames=route==0?4:45;
        options.race.fast=true;options.race.max_frames=route==3?340:10;options.race.opponent_seed=12345;
        options.observe_stage=[&](const ChampionshipProgress& progress){step=progress.step();stages.push_back(step);};
        options.pit.menu.before_frame=[&](unsigned frame){
            if(frame==1)release();if(route==0)return;
            const bool skip=(route==2 || route==3) && step==ChampionshipStep::QualifyingPit;
            if(frame==3)key(skip?SDL_SCANCODE_V:SDL_SCANCODE_X,true);
            if(frame==4)release();
            if(frame==18){key(SDL_SCANCODE_LEFT,true);key(SDL_SCANCODE_X,true);}
            if(frame==19)release();
            if(frame==33)key(SDL_SCANCODE_X,true);
            if(frame==34)release();
        };
        options.race.before_frame=[&](unsigned frame){
            if(route>=4 && step==ChampionshipStep::Qualifying){release();
                if(frame==3)key(SDL_SCANCODE_RETURN,true);
                if(frame==5)key(SDL_SCANCODE_DOWN,true);
                if(frame==7)key(SDL_SCANCODE_X,true);
            }else{if(frame==1)release();if(frame==3 && route!=3)key(SDL_SCANCODE_BACKSPACE,true);}};
        options.race.observe=[&](unsigned frame,const CarSlot&,const Image&){if(route==4 && step==ChampionshipStep::Qualifying && frame==5){
            auto path=std::filesystem::path(argv[1]).parent_path()/"pc/test-output/championship/qualifying-pause.bmp";
            std::filesystem::create_directories(path.parent_path());platform.save_frame(path);}};
        options.race.observe_cars=[&](unsigned frame,std::span<const CarSlot> cars){
            ++race_frames;++total_frames;check(cars.size()==(step==ChampionshipStep::Final?6:1),"Wrong session race phase");
            if(frame==1 && step==ChampionshipStep::Final)check(cars[0].phys.rank==6,"Skipped qualifying did not put player last");
        };
        options.race.championship_completed=[](const ChampionshipRaceResult&){throw std::runtime_error("Aborted race awarded a result");};
        auto action=run_championship_session(platform,argv[1],game,0,options);
        check(action==(route==0 || route==3?RaceAction::FrameLimit:RaceAction::Back),"Wrong session exit status");
        check(game.day()==day+1 && game.credits()==credits && game.car(0)==original && game.car_count()==1,"Aborted session altered garage/rewards or advanced day twice");
        check(stages.front()==ChampionshipStep::QualifyingPit,"Missing entry pit");
        if(route==1)check(stages==std::vector<ChampionshipStep>{ChampionshipStep::QualifyingPit,ChampionshipStep::Qualifying},"Qualifying route incorrect");
        if(route==2 || route==3)check(stages==std::vector<ChampionshipStep>{ChampionshipStep::QualifyingPit,ChampionshipStep::FinalPit,ChampionshipStep::Final},"Skip-to-final route incorrect");
        if(route>=4)check(stages==std::vector<ChampionshipStep>{ChampionshipStep::QualifyingPit,ChampionshipStep::Qualifying,ChampionshipStep::FinalPit,ChampionshipStep::Final},"Paused qualifying skip did not reach final");
        check(race_frames==(route==0?0:route==3?340:route>=4?8:2),"Unexpected session race duration");
        check(platform.queued_audio_frames()==0,"Session retained audio");release();platform.poll();
        if(controller){SDL_CloseJoystick(controller);controller=nullptr;check(SDL_DetachVirtualJoystick(device),"Detach session controller");platform.poll();}
    }
    std::cout<<"PASS: live championship pit, qualifying abort, skipped qualifying to six-car final, frame limits, "<<total_frames<<" race frames, day and garage preservation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
