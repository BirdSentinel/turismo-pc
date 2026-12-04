#include "simulation_time_trial.hpp"
#include "replay_input.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
void release(){for(auto code:{SDL_SCANCODE_X,SDL_SCANCODE_V,SDL_SCANCODE_DOWN,SDL_SCANCODE_UP,SDL_SCANCODE_RIGHT,SDL_SCANCODE_RETURN})key(code,false);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;CarDatabase db{std::filesystem::path(argv[1])};auto car=db.settings("tstln",0);auto saved=car;
    std::filesystem::create_directories(argv[2]);
    for(unsigned scenario:{0u,1u,3u,4u,2u}){
        unsigned menus=0,races=0,frames=0,record_views=0,play_frames=0,browsers=0,ghost_frames=0;SimulationTimeTrialOptions options;
        std::array<std::uint8_t,46048> state{};auto before=state;options.state=state;
        options.race.simulation_completed=[](const TimeAttackResult&){throw std::runtime_error("Aborted run submitted a record");};
        options.menu.fast=true;options.menu.max_frames=40;options.race.fast=true;options.race.max_frames=360;
        options.playback.fast=true;options.playback.max_frames=400;
        options.playback.before_frame=[&](unsigned frame){if(frame==1)release();};
        options.playback.observe=[&](unsigned,const CarSlot&,const Image& image){++play_frames;check(image.width==320 && image.height==240,"Replay resolution");};
        options.playback.simulation_completed=[](const TimeAttackResult&){throw std::runtime_error("Session playback changed records");};
        auto replay_dir=std::filesystem::path(argv[2])/("session-replay-"+std::to_string(SDL_GetTicksNS()));
        if(scenario==3 || scenario==4)options.replay_directory=replay_dir;
        if(scenario==4){SystemData system(argv[1]);ReplayInput input;PlayerPad pad{};pad.connected=1;pad.buttons=4;
            for(unsigned i=0;i<330;++i)input.record(pad);input.finish();
            RaceReplay fixture{resolve_simulation_time_trial(system,db,car,0),123,input.bytes(),123456,car};
            write_replay_file(replay_dir/"ghost.gtr",fixture,system);}
        options.race.observe_ghost=[&](unsigned,const CarSlot&,bool active){if(active)++ghost_frames;};
        options.browser.fast=true;options.browser.max_frames=10;
        options.browser.before_frame=[&](unsigned frame){if(frame==1){release();++browsers;}if(frame==3)key(SDL_SCANCODE_X,true);};
        options.menu.before_frame=[&](unsigned frame){
            if(frame==1){++menus;release();}
            if(scenario==4){
                if(menus<=2){if(frame==3 || frame==4)key(menus==1?SDL_SCANCODE_DOWN:SDL_SCANCODE_UP,frame==3);if(frame==5)key(SDL_SCANCODE_X,true);}
                else if(frame==3)key(SDL_SCANCODE_V,true);
                return;
            }
            if(scenario==3){
                if(menus<=2 && frame==3)key(SDL_SCANCODE_X,true);
                if(menus==3){if(frame>=3 && frame<=10)key(SDL_SCANCODE_DOWN,(frame&1)!=0);if(frame==11)key(SDL_SCANCODE_X,true);}
                if(menus==4 && frame==3)key(SDL_SCANCODE_V,true);
                return;
            }
            if(scenario==2 && frame==3){SDL_Event quit{};quit.type=SDL_EVENT_QUIT;check(SDL_PushEvent(&quit),"Quit injection");return;}
            if(scenario==0 || menus==3){if(frame==3)key(SDL_SCANCODE_V,true);return;}
            if(menus==1 && frame==3)key(SDL_SCANCODE_X,true);
            if(menus==2){
                if(frame>=3 && frame<=8)key(SDL_SCANCODE_DOWN,(frame&1)!=0);
                if(frame==9 || frame==10)key(SDL_SCANCODE_X,frame==9);
                if(frame==11 || frame==12)key(SDL_SCANCODE_RIGHT,frame==11);
                if(frame==25 || frame==26)key(SDL_SCANCODE_V,frame==25);
                if(frame>=27 && frame<=30)key(SDL_SCANCODE_UP,(frame&1)!=0);
                if(frame==31)key(SDL_SCANCODE_X,true);
            }
        };
        options.menu.observe_time_records=[&](unsigned frame,unsigned course,const Image&){++record_views;check(course==(frame<11?0u:1u),"Session did not forward Simulation records");};
        options.menu.observe=[&](unsigned frame,const QuickMenuState& state,const Image& image){
            check(state.kind==7 && image.width==320 && image.height==240,"Wrong Simulation menu/resolution");
            check(state.menu->count==((menus==1 || (scenario==4 && menus==2))?3:7),"Wrong pre/post menu");
            if(scenario==3 && frame==2 && menus>=2)check(state.menu->selected==(menus==4?4:0),"Replay/save return lost menu selection");
            if(scenario==1 && frame==2)platform.save_frame(std::filesystem::path(argv[2])/(menus==1?"time-trial-start.bmp":"time-trial-post.bmp"));
        };
        options.race.before_frame=[&](unsigned frame){
            if(frame==1){++races;release();key(SDL_SCANCODE_X,true);}
            if(frame==344)key(SDL_SCANCODE_X,false);
            if(frame==345 || frame==346)key(SDL_SCANCODE_RETURN,frame==345);
            if(frame>=347 && frame<=350)key(SDL_SCANCODE_DOWN,(frame&1)!=0);
            if(frame==351)key(SDL_SCANCODE_X,true);
        };
        options.race.observe=[&](unsigned,const CarSlot&,const Image& image){++frames;check(image.width==320 && image.height==240,"Race resolution");};
        auto action=run_simulation_time_trial(platform,argv[1],0,car,options);
        std::cout<<"scenario "<<scenario<<" action "<<int(action)<<" menus "<<menus<<" races "<<races<<" replay frames "<<play_frames<<" browsers "<<browsers<<'\n';
        check(action==(scenario==2?RaceAction::Closed:RaceAction::Back),"Session did not exit/close");
        check(menus==(scenario==3?4u:(scenario==1 || scenario==4)?3u:1u) && races==((scenario==3 || scenario==4)?1u:scenario==1?2u:0u),"Start/retry/exit routing");
        if(scenario==4){check(ghost_frames==329 && browsers==1,"Loaded Simulation ghost did not run");std::filesystem::remove(replay_dir/"ghost.gtr");std::filesystem::remove(replay_dir);}
        if(scenario==3){check(play_frames>=340 && browsers==1,"Replay/save menu dispatch missing");
            auto path=replay_dir/"Replay 0001.gtr";SystemData system(argv[1]);auto replay=read_replay_file(path,system);
            check(replay.garage_settings==car && replay.total_ms==0,"Session saved wrong garage replay");
            auto loaded=run_replay_browser(platform,argv[1],replay_dir,nullptr,options.browser);
            check(loaded.action==ReplayBrowserAction::Loaded && loaded.replay && loaded.replay->garage_settings==car,"Replay browser did not reload Simulation recording");
            std::filesystem::remove(path);std::filesystem::remove(replay_dir);}
        check(record_views==(scenario==1?16u:0u),"Session Records child missing");
        check((scenario!=1 || frames>=680) && car==saved && state==before && platform.queued_audio_frames()==0,"Race/save/audio lifecycle");
        release();platform.poll();
    }
    std::cout<<"PASS: Simulation start/cancel, pause exit/retry, records, replay, save/browser reload, preserved menu selection, close propagation and audio cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
