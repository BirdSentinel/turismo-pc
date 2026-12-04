#include "ranking_menu.hpp"
#include "quick_screen.hpp"
#include "time_attack_progress.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");SystemData system(argv[1]);Bytes records(2332);
    for(bool hifi:{false,true})for(unsigned course=0;course<(hifi?3u:8u);++course){
        for(unsigned row=0;row<8;++row)store_time_attack_result(records,{hifi,course,system.car_index("tspnn"),60000,120000+row*1000,{}});
    }
    RankingMenu locked(argv[1],system,records,false,3);locked.update(Right);check(locked.course()==0,"Locked courses not skipped");
    for(unsigned i=0;i<12;++i)locked.update();locked.update(Left);check(locked.course()==3,"Reverse tab wrap");
    records[2300]=records[2301]=records[2302]=1;
    RankingMenu unlocked(argv[1],system,records,false,3);unlocked.update(Right);check(unlocked.course()==4,"Unlocked course not available");
    for(unsigned i=0;i<20;++i)unlocked.update(Down);check(unlocked.center_row()==6,"Bottom list clamp");
    for(unsigned i=0;i<20;++i)unlocked.update(Up);check(unlocked.center_row()==2,"Top list clamp");
    check(unlocked.update(Cross).back,"Confirm exit");
    PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));Platform platform;
    std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});std::filesystem::create_directories(argv[2]);
    for(bool hifi:{false,true}){
        RankingMenu menu(argv[1],system,records,hifi,0);
        for(unsigned frame=0;frame<16;++frame){
            if(frame==1)menu.update(Right);else menu.update();
            if(frame==14)menu.update(Down);
            const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);menu.draw(drawing,frame);
            if(frame==0 || frame==7 || frame==15){platform.present(renderer.read_display(0,0,320,240));
                platform.save_frame(std::filesystem::path(argv[2])/(std::string(hifi?"hifi":"tt")+"-records-"+std::to_string(frame)+".bmp"));}
        }
        check(menu.course()==1,"Tab animation final course");check(menu.update(Triangle).sounds==std::vector<unsigned>{2},"Cancel cue");
    }
    ArcadeRaceSelection selection;selection.mode=6;auto request=resolve_race(system,selection);QuickMenu quick(6,false,0);
    QuickScreenOptions options;options.fast=true;options.max_frames=30;options.records=records;unsigned views=0;
    auto key=[](SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;SDL_PushEvent(&event);};
    options.before_frame=[&](unsigned frame){
        if(frame==1 || frame==3)key(SDL_SCANCODE_DOWN,true);if(frame==2 || frame==4)key(SDL_SCANCODE_DOWN,false);
        if(frame==5)key(SDL_SCANCODE_X,true);if(frame==6)key(SDL_SCANCODE_X,false);
        if(frame==7)key(SDL_SCANCODE_RIGHT,true);if(frame==8)key(SDL_SCANCODE_RIGHT,false);
        if(frame==22 || frame==24)key(SDL_SCANCODE_V,true);if(frame==23)key(SDL_SCANCODE_V,false);
    };
    options.observe_rankings=[&](unsigned frame,unsigned course,const Image&){++views;check(course==(frame<7?0u:1u),"SDL ranking tabs");};
    auto result=run_quick_screen(platform,argv[1],request,quick,options);
    check(result.action==QuickAction::Exit && views==17 && quick.state().menu->selected==2,"Ranking child return lifecycle");
    std::cout<<"PASS: ranking course unlocks, original tab navigation/animation, row clamps, record rendering and SDL child lifecycle\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
