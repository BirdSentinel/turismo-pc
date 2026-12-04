#include "speed_test_session.hpp"
#include "save_game.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Session input");}
void release(){for(auto code:{SDL_SCANCODE_X,SDL_SCANCODE_RETURN,SDL_SCANCODE_BACKSPACE,SDL_SCANCODE_V,SDL_SCANCODE_DOWN,SDL_SCANCODE_UP})key(code,false);}
std::vector<int> snapshot(const CarSlot& slot){auto& c=slot.phys;std::vector<int> out(std::begin(c.pos),std::end(c.pos));out.insert(out.end(),std::begin(c.axis_x),std::end(c.axis_x));out.insert(out.end(),{c.rpm,c.course_dist,c.finished,int(slot.finish_time),int(c.travel)});return out;}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    for(unsigned kind=0;kind<3;++kind){Bytes state(46048);SimulationState game(state);game.enter();check(game.grant_prize_car(system,db,"tspnn",0),"Grant test car");game.select_car(0,&db);
        auto day=game.day(),credits=game.credits();unsigned attempts=0,menus=0,awards=0,names=0,played=0,record_views=0;std::vector<std::vector<int>> frames;Bytes saved_state;std::optional<RaceReplay> first;
        SpeedTestSessionOptions options;options.race.fast=options.playback.fast=options.result.fast=options.menu.fast=options.browser.fast=true;
        options.race.max_frames=2000;options.playback.max_frames=2000;options.result.max_frames=125;options.menu.max_frames=30;options.browser.max_frames=8;
        options.replay_directory=std::filesystem::path(argv[2])/("session-"+std::to_string(SDL_GetTicksNS())+"-"+std::to_string(kind));
        options.race.before_frame=[&](unsigned f){release();if(f==1)++attempts;if(attempts==1)key(SDL_SCANCODE_X,true);if((attempts==2 && f==3) || (kind==2 && f==350))key(SDL_SCANCODE_BACKSPACE,true);};
        options.race.observe=[&](unsigned,const CarSlot& car,const Image&){if(attempts==1)frames.push_back(snapshot(car));};
        options.race.recorded=[&](RaceReplay value){if(attempts==1)first=std::move(value);};
        options.race.speed_test_completed=[&](const SpeedTestResult& value){++awards;check(value.kind==kind && value.time_ms>0,"Wrong speed award");};
        options.result.before_frame=[](unsigned f){release();if(f==110)key(SDL_SCANCODE_X,true);if(f==115)key(SDL_SCANCODE_RETURN,true);};
        options.result.name_entered=[&](std::string_view){++names;};
        options.menu.before_frame=[&](unsigned f){release();if(f==1){++menus;if(menus==1)saved_state=state;}
            if(menus==1 && f==3)key(SDL_SCANCODE_X,true);
            if(menus==2){if(f==1 || f==3 || f==5)key(SDL_SCANCODE_DOWN,true);if(f==7)key(SDL_SCANCODE_X,true);}
            if(menus==3){if(f==1 || f==9)key(SDL_SCANCODE_UP,true);if(f==3 || f==11)key(SDL_SCANCODE_X,true);if(f==5)key(SDL_SCANCODE_DOWN,true);if(f==7)key(SDL_SCANCODE_V,true);}
            if(menus==4 && f==3)key(SDL_SCANCODE_V,true);
        };
        options.menu.observe_speed_records=[&](unsigned,unsigned,const Image&){++record_views;};
        options.playback.before_frame=[](unsigned){release();};
        options.playback.observe=[&](unsigned,const CarSlot& car,const Image&){check(played<frames.size() && snapshot(car)==frames[played],"Session replay diverged");++played;check(state==saved_state,"Replay modified saved progression");};
        options.browser.before_frame=[](unsigned f){release();if(f==3)key(SDL_SCANCODE_X,true);};
        check(run_speed_test_session(platform,argv[1],game,kind,options)==RaceAction::Back,"Speed session failed to return");release();platform.poll();
        check(attempts==2 && menus==4 && awards==(kind==2?0u:1u) && names==awards && played==frames.size() && record_views==4,"Missing session transitions or duplicate award");
        check(day==game.day() && credits==game.credits() && game.car_count()==1 && platform.queued_audio_frames()==0,"Speed session progression/audio isolation");
        auto restored=read_replay_file(options.replay_directory/"Replay 0001.gtr",system);check(first && pack_replay_file(restored,system)==pack_replay_file(*first,system),"Session saved wrong replay");
        auto table=game.speed_records().table(kind);check((table[12] || table[13])==(kind<2),"Aborted test stored a record or completion lost");
        Bytes reloaded(46048);unpack_game_save(reloaded,pack_game_save(state));auto records=SpeedTestRecords(reloaded).table(kind);check(std::equal(records.begin(),records.end(),table.begin()),"Session records lost on save");
        std::cout<<"kind "<<kind<<": "<<played<<" exact replay frames, result/save/records/retry/exit passed\n";
    }
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
