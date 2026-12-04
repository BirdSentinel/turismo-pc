#include "grid_menu.hpp"
#include "quick_screen.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;
    event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Grid key injection");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");SystemData system(argv[1]);auto request=resolve_race(system,{});
    auto opponents=select_arcade_opponents(system,request.car_id,request.selection.color,0,1234);
    std::array<OpponentEntry,6> entries;entries[0]={request.car_id,static_cast<unsigned>(request.selection.color),5};
    std::copy(opponents.entries.begin(),opponents.entries.end(),entries.begin()+1);
    GridMenu grid(entries);check(!grid.update().back,"Initial grid exit");
    check(!grid.update(Up).back && grid.selected()==5,"Grid upward wrap");
    check(!grid.update(0,Down).back && grid.selected()==0,"Grid repeat downward wrap");
    auto confirm=grid.update(Cross);check(confirm.back && confirm.sounds==std::vector<unsigned>{4},"Grid confirm sound/exit");
    GridMenu cancel(entries);auto back=cancel.update(Triangle);check(back.back && back.sounds==std::vector<unsigned>{2},"Grid cancel sound/exit");
    PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));
    for(unsigned row=0;row<6;++row){if(row)grid.update(Down);else grid.update();unsigned calls=0;
        grid.draw(drawing,system,"Grid",0,[&](int ot,int x,int y,int,int focal,unsigned index){++calls;
            check(ot==40 && x==196 && y==136 && focal==520,"Grid preview placement");
            check(entries[index].grid_slot==row,"Grid preview does not match starting position");});check(calls==1,"Missing selected car");}
    auto invalid=entries;invalid[1].grid_slot=invalid[0].grid_slot;bool rejected=false;
    try{GridMenu bad(invalid);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Duplicate grid slot accepted");
    Platform platform;QuickMenu menu(0,false,0);QuickScreenOptions options;options.grid=entries;options.fast=true;options.max_frames=30;
    options.before_frame=[](unsigned frame){
        if(frame==1 || frame==3 || frame==7)key(SDL_SCANCODE_DOWN,true);
        if(frame==2 || frame==4 || frame==8)key(SDL_SCANCODE_DOWN,false);
        if(frame==5)key(SDL_SCANCODE_X,true);if(frame==6)key(SDL_SCANCODE_X,false);
        if(frame==10 || frame==12)key(SDL_SCANCODE_V,true);if(frame==11)key(SDL_SCANCODE_V,false);
    };
    unsigned grid_frames=0;std::filesystem::create_directories(argv[2]);
    options.observe_grid=[&](unsigned frame,unsigned selected,const Image& image){++grid_frames;
        check(selected==(frame<7?0u:1u),"SDL grid navigation");check(image.width==320 && image.height==240,"Grid resolution");
        if(frame==5 || frame==9)platform.save_frame(std::filesystem::path(argv[2])/("grid-"+std::to_string(frame)+".bmp"));};
    auto result=run_quick_screen(platform,argv[1],request,menu,options);
    check(result.status==QuickScreenStatus::Command && result.action==QuickAction::Exit && grid_frames==5,"Grid child lifecycle");
    check(menu.state().menu->selected==2 && platform.queued_audio_frames()==0,"Grid return changed parent selection/audio");
    std::cout<<"PASS: original grid selection/wrap, grid-slot to preview mapping, confirm/cancel, SDL child navigation and parent restoration\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
