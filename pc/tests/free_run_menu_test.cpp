#include "free_run_menu.hpp"
#include "free_run_records.hpp"
#include "quick_screen.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");SystemData system(argv[1]);Bytes state(46048);FreeRunRecords records(state);
    for(unsigned course=0;course<21;++course){records.store({false,course,system.car_index("tspnn"),60000+course*100,120000+course*200});
        for(unsigned row=0;row<2;++row)for(unsigned i=0;i<12;++i)state[free_run_records_offset+course*56+row*28+i]='A'+i;
    }
    auto before=state;Platform platform;PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});std::filesystem::create_directories(argv[2]);
    auto render=[&](FreeRunMenu& menu,unsigned frame){const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);menu.draw(drawing,frame);return renderer.read_display(0,0,320,240);};
    FreeRunMenu menu(argv[1],system,state,0);
    for(unsigned course=0;course<21;++course){
        check(menu.course()==course,"Simulation course order");auto image=render(menu,0);
        if(course==0 || course==10 || course==20){platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/("time-records-"+std::to_string(course)+".bmp"));}
        auto step=menu.update(Right);check(step.sounds==std::vector<unsigned>{1} && !step.back,"Original tab sound/action");
        for(unsigned f=0;f<12;++f){render(menu,f);menu.update();}
    }
    check(menu.course()==0,"Last course did not wrap");menu.update(Left);check(menu.course()==20,"Reverse wrap");
    check(menu.update(Cross).back && menu.update(Triangle).sounds==std::vector<unsigned>{2},"Confirm/cancel during tab slide");
    FreeRunMenu full(argv[1],system,state,0);auto populated=render(full,0);
    auto changed=state;changed[free_run_records_offset+11]='Z';FreeRunMenu long_name(argv[1],system,changed,0);
    check(render(long_name,0).pixels!=populated.pixels,"Twelfth name character not rendered");
    Bytes blank(46048);FreeRunMenu empty(argv[1],system,blank,0);check(render(empty,0).pixels!=populated.pixels,"Empty records indistinguishable");
    bool rejected=false;try{FreeRunMenu invalid(argv[1],system,state,21);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid course accepted");
    CarDatabase database{std::filesystem::path(argv[1])};auto request=resolve_simulation_time_trial(system,database,database.settings("tstln",0),20);
    QuickMenu quick(1,false,20,false,false,false,{true,false,true});QuickScreenOptions options;options.fast=true;options.max_frames=30;options.simulation_records=state;unsigned views=0;
    options.before_frame=[](unsigned f){
        if(f<=6)key(SDL_SCANCODE_DOWN,(f&1)!=0);
        if(f==7 || f==8)key(SDL_SCANCODE_X,f==7);
        if(f==9 || f==10)key(SDL_SCANCODE_RIGHT,f==9);
        if(f==24 || f==26)key(SDL_SCANCODE_V,true);if(f==25)key(SDL_SCANCODE_V,false);
    };
    options.observe_time_records=[&](unsigned frame,unsigned course,const Image&){++views;check(course==(frame<9?20u:0u),"SDL record course wrap");};
    auto result=run_quick_screen(platform,argv[1],request,quick,options);
    check(result.action==QuickAction::Exit && views==17 && quick.state().menu->selected==3,"Records child/menu return");
    check(state==before && platform.queued_audio_frames()==0,"Record screen modified save or retained audio");
    std::cout<<"PASS: 21 Simulation course records, native tab animation/wrap, full 12-byte names, empty slots, SDL Records child/return and unchanged save\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
