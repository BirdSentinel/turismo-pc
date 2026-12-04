#include "championship_session.hpp"
#include "save_game.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Keyboard injection");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    for(unsigned scenario=0;scenario<7;++scenario){
        Bytes state(46048);SimulationState game(state);game.enter();
        for(unsigned i=0;i<3;++i)state[16556+i]=1;
        unsigned series=scenario==3?0:3,rank=scenario==2?1:0;
        if(scenario==1)state[16557]=2;
        if(scenario>=1 && scenario<=4){unsigned cap=2000000000;for(unsigned i=0;i<4;++i)state[68+i]=cap>>(8*i);}
        auto expected=state;SimulationState reference(expected);reference.advance_day();
        auto award=reference.award_championship(system,db,series,rank,123,456);
        check(award.result.ending==(scenario==0 || scenario>=4),"Ending fixture condition");
        ChampionshipSessionOptions options;options.prize_seed=123;options.paint_seed=456;
        options.credits.fast=options.champion.fast=options.car_award.fast=options.ending.fast=true;
        options.credits.max_frames=350;options.champion.max_frames=140;options.car_award.max_frames=100;
        unsigned credits_seen=0,champion_seen=0,car_seen=0,ending_seen=0,finished=0;
        options.credits.before_frame=[](unsigned f){key(SDL_SCANCODE_X,f%2==0);key(SDL_SCANCODE_V,f%2==0);};
        options.credits.observe=[&](unsigned,const PrizeState&,const Image&){++credits_seen;};
        options.champion.before_frame=[](unsigned f){key(SDL_SCANCODE_V,false);key(SDL_SCANCODE_X,f>100 && f%2==0);};
        options.champion.observe=[&](unsigned,const ChampionState&,const Image&){++champion_seen;check(credits_seen>0,"Champion before credits");};
        options.car_award.before_frame=[](unsigned f){key(SDL_SCANCODE_X,f>75 && f%2==0);};
        options.car_award.observe=[&](unsigned,unsigned,const Image&){++car_seen;check(champion_seen>0,"Prize car before trophy");};
        options.ending.max_ticks=scenario==5?2:110;
        options.ending.before_tick=[&](unsigned f){
            key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_V,false);key(SDL_SCANCODE_RETURN,f==3);
            if(scenario==6 && f==2){SDL_Event e{};e.type=SDL_EVENT_QUIT;SDL_PushEvent(&e);}
        };
        options.ending.observe=[&](unsigned,unsigned,const EndingCreditsFrame&,const Image&){
            ++ending_seen;check(state==expected,"Ending lost championship rewards");
            if(award.show_menu())check(credits_seen && champion_seen && (!award.car_added || car_seen),"Ending before reward screens");
        };
        options.ending_finished=[&]{++finished;check(ending_seen>0,"Ending completion before playback");};
        auto action=finish_championship_session(platform,argv[1],game,series,rank,options);
        check(action==(scenario==5?RaceAction::FrameLimit:scenario==6?RaceAction::Closed:RaceAction::Back),"Championship ending exit status");
        check(finished==unsigned(scenario==0 || scenario==4),"Incorrect front-end return request");
        check(bool(ending_seen)==award.result.ending,"Ending launch condition");
        check(state==expected && platform.queued_audio_frames()==0,"Completion changed rewards twice or leaked audio");
        Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(state));
        check(SimulationState(loaded).credits()==game.credits() && SimulationState(loaded).car_count()==game.car_count(),"Ending rewards did not survive save");
        for(unsigned i=0;i<4;++i)check(loaded[16556+i]==state[16556+i],"Ending trophies did not survive save");
        key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_V,false);key(SDL_SCANCODE_RETURN,false);platform.poll();
    }
    std::cout<<"PASS: championship rewards -> ending, nonwinning/missing-trophy/other-series gating, capped credits, movie limit/close and save roundtrip\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
