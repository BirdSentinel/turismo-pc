#include "race.hpp"
#include "license_session.hpp"
#include "save_game.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"License key input");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};std::filesystem::create_directories(argv[2]);unsigned frames=0;
    for(auto exam:{std::pair{0u,0u},std::pair{0u,2u},std::pair{0u,7u},std::pair{1u,6u}}){
        auto request=resolve_license_race(system,db,exam.first,exam.second);RaceOptions options;options.license=LicenseRace{exam.first,exam.second};options.license_briefing=false;options.fast=true;options.max_frames=340;
        std::uint64_t energy=0;unsigned first_finish=0;int maximum_speed=0;
        options.before_frame=[&](unsigned f){if(f==1)key(SDL_SCANCODE_X,true);};
        options.observe_cars=[](unsigned,std::span<const CarSlot> cars){check(cars.size()==1,"License has opponents");};
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){for(auto sample:pcm)energy+=std::abs(int(sample));};
        options.observe=[&](unsigned f,const CarSlot& slot,const Image& image){++frames;check(image.width==320 && image.height==240,"License native resolution");
            maximum_speed=std::max(maximum_speed,int(slot.phys.fwd_speed));
            if(slot.phys.finished && !first_finish)first_finish=f;
            if(f==340){platform.save_frame(std::filesystem::path(argv[2])/(std::to_string(exam.first)+"-"+std::to_string(exam.second)+".bmp"));
                std::cout<<exam.first<<":"<<exam.second<<" speed "<<slot.phys.fwd_speed<<" rpm "<<slot.phys.rpm<<" throttle "<<slot.phys.throttle<<" drive "<<int(slot.phys.drive_mode)<<" finish "<<first_finish<<std::endl;
                check(maximum_speed>1000,"License player never moved");}};
        check(run_race(platform,argv[1],request,options)==RaceAction::FrameLimit && energy>0,"Live license did not run/audio missing");
        check(platform.queued_audio_frames()==0,"License exit retained audio");key(SDL_SCANCODE_X,false);platform.poll();
        options={};options.license=LicenseRace{exam.first,exam.second};options.license_briefing=false;options.fast=true;options.max_frames=4;
        options.before_frame=[](unsigned f){if(f==2)key(SDL_SCANCODE_BACKSPACE,true);};
        check(run_race(platform,argv[1],request,options)==RaceAction::Back,"License abort failed");key(SDL_SCANCODE_BACKSPACE,false);platform.poll();
    }
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="License failure driver";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach license controller");platform.poll();auto* stick=SDL_OpenJoystick(device);check(stick!=nullptr,"Open license controller");
    auto request=resolve_license_race(system,db,0,0);RaceOptions failure;failure.license=LicenseRace{0,0};failure.license_briefing=false;failure.fast=true;failure.max_frames=2400;
    unsigned finish_frame=0;std::optional<LicenseRaceResult> result;
    failure.before_frame=[&](unsigned f){check(SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_SOUTH,!finish_frame || f!=finish_frame+35),"License controller gas/confirm");SDL_UpdateJoysticks();};
    failure.observe=[&](unsigned f,const CarSlot& car,const Image&){if(car.phys.finished && !finish_frame)finish_frame=f;if(finish_frame && f==finish_frame+34)platform.save_frame(std::filesystem::path(argv[2])/"natural-failure.bmp");};
    failure.license_completed=[&](const LicenseRaceResult& value){check(!result,"Duplicate license completion");result=value;};
    Bytes state(46048);SimulationState game(state);game.enter();auto before=state;
    LicenseAttemptOptions attempt;attempt.race=failure;attempt.paint_seed=7;
    auto completed=run_license_attempt(platform,argv[1],game,0,0,attempt);
    check(completed.action==RaceAction::Back && result && finish_frame>241,"License did not finish through controller confirmation");
    check(completed.award && !completed.award->result.medal && !completed.award->car_added && game.day()==2,"Failed attempt progression");
    for(unsigned i=0;i<state.size();++i)if(i<72 || i>=76)check(state[i]==before[i],"Failed attempt changed more than day");
    check(result->outcome!=1 && !result->medal && platform.queued_audio_frames()==0,"Failed license awarded medal or retained audio");
    SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(device),"Detach license controller");
    platform.poll();attempt={};attempt.race.fast=true;attempt.race.max_frames=4;
    attempt.race.before_frame=[](unsigned f){if(f==2)key(SDL_SCANCODE_BACKSPACE,true);};
    auto aborted=run_license_attempt(platform,argv[1],game,0,0,attempt);
    check(aborted.action==RaceAction::Back && !aborted.race && !aborted.award && game.day()==3,"Aborted attempt awarded result or failed to advance day");
    key(SDL_SCANCODE_BACKSPACE,false);platform.poll();
    auto saved=state;bool rejected=false;try{run_license_attempt(platform,argv[1],game,3,0,attempt);}catch(const std::out_of_range&){rejected=true;}
    check(rejected && state==saved,"Invalid exam changed progression");
    auto path=std::filesystem::path(argv[2])/"live-attempt.sav";write_game_save(path,state);Bytes loaded(46048);check(load_game_save(path,loaded) && SimulationState(loaded).day()==3,"Live attempt save/reload");
    std::cout<<"PASS: "<<frames<<" live SDL license frames across four modes, natural B-1 failure at frame "<<finish_frame<<" outcome "<<result->outcome<<", keyboard/controller, rendering/audio/abort/confirmation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
