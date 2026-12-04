#include "speed_record_menu.hpp"
#include "speed_test_records.hpp"
#include "quick_screen.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Record input");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");SystemData system(argv[1]);Bytes state(46048);SpeedTestRecords records(state);
    for(unsigned kind=0;kind<3;++kind)for(unsigned row=0;row<20;++row){int rank=records.store(kind,kind==2?200-row:13000+row*100,system.car_index("tspnn"));records.name(kind,rank,"DRIVER"+std::to_string(row+1));}
    auto original=state;Platform platform;PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));
    std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});std::filesystem::create_directories(argv[2]);
    for(unsigned kind=0;kind<3;++kind){
        SpeedRecordMenu menu(argv[1],system,records.table(kind),kind);menu.update();check(menu.center_row()==2,"Initial record window clamp");
        for(unsigned row=0;row<30;++row)menu.update(Down);check(menu.center_row()==18,"Bottom record clamp");
        for(unsigned frame=0;frame<16;++frame){menu.update();const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);menu.draw(drawing,frame);}
        platform.present(renderer.read_display(0,0,320,240));platform.save_frame(std::filesystem::path(argv[2])/("speed-records-"+std::to_string(kind)+".bmp"));
        for(unsigned row=0;row<30;++row)menu.update(Up);check(menu.center_row()==2,"Top record clamp");
        check(menu.update(Triangle).back && menu.update(Cross).back,"Record exit commands");
        auto request=resolve_race(system,{});request.selection.mode=5;request.selection.course=kind;request.course_id=system.course_index(kind==2?"maxspeed":"TC_lisence");
        QuickMenu quick(5,false,kind,true,false,false,{true});quick.update(Down);quick.update(Down);
        QuickScreenOptions options;options.fast=true;options.max_frames=30;options.speed_records=records.table(kind);unsigned views=0;
        options.before_frame=[](unsigned f){if(f==2 || f==3)key(SDL_SCANCODE_X,f==2);if(f==5 || f==6)key(SDL_SCANCODE_DOWN,f==5);if(f==20 || f==21 || f==23 || f==24)key(SDL_SCANCODE_V,(f&1)==0);};
        options.observe_speed_records=[&](unsigned f,unsigned row,const Image& image){++views;check(image.width==320 && image.height==240,"Records resolution");if(f>5)check(row==3,"Record scroll input");};
        auto result=run_quick_screen(platform,argv[1],request,quick,options);key(SDL_SCANCODE_V,false);platform.poll();
        check(result.status==QuickScreenStatus::Command && result.action==QuickAction::Exit && views==18 && quick.state().menu->selected==2,"Records child return flow");
        check(platform.queued_audio_frames()==0 && state==original,"Record viewer mutated save or leaked audio");
    }
    std::cout<<"PASS: three original 20-place speed record lists, scrolling/clamps, time/mph drawing and SDL Records child return\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
