#include "menu.hpp"
#include "platform.hpp"
#include "../src/GTOS/menu_list.h"
#include "../include/menu_input.h"
#include "../include/choice.h"
#include "../include/texture_sprite.h"
#include <iostream>
#include <stdexcept>
extern "C" {
void menu_list_reset(MenuList*);
int menu_list_update(MenuList*,MenuInput*),menu_list_idle(MenuList*);
void menu_list_draw(Info*,int,MenuList*,int,int,int,int);
void choice_open_first_gtos(Choice*),choice_restart_slide(void*);
int choice_input_gtos(Choice*,unsigned short*);
void choice_draw(int,Choice*,int,int,int,int,int,int);
}
using namespace turismo;
void check(bool v,const char* msg){if(!v)throw std::runtime_error(msg);}
int main(int argc,char** argv) {
    try {
        PrimitiveRenderer renderer;MenuRenderer menu(renderer);
        const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
        std::array<std::uint16_t,64*16> pixels;pixels.fill(0x7fff);renderer.upload(640,0,64,16,pixels);
        TextureSprite sprite{0x10a,0,0,64,16,(16<<16)|64};
        struct Item {unsigned flags;TextureSprite* sprite;int value;};
        static_assert(sizeof(Item)==12 && sizeof(MenuList)==16 && sizeof(Choice)==16);
        Item items[]={{1,&sprite,0},{0x41,&sprite,0},{1,&sprite,0}};
        MenuList list{3,0,256,48,0,reinterpret_cast<char*>(items),0,0,0,0};
        MenuInput input{};int sounds=0;
        auto poll=[&]{return menu.invoke([&]{return menu_list_update(&list,&input);},[&](int){++sounds;});};
        menu_list_reset(&list);input.pressed=0x20;
        check(poll()==-3 && list.selected==2 && list.previous==0 && list.direction==2,"List did not skip disabled item");
        input.pressed=0x4000;
        for(int frame=0;frame<12;++frame)check(poll()==-1,"Selection accepted during slide");
        check(list.direction==0 && poll()==2,"List confirmation after slide");
        input.pressed=0x20;check(poll()==-3 && list.selected==0,"List wrap");
        for(int frame=0;frame<6;++frame)menu_list_idle(&list);
        Info info{};menu.render([&]{menu_list_draw(&info,0,&list,160,80,255,1);});
        check(info.previous==2 && info.current==0 && info.prev_x==32 && info.x==288 && info.alpha==127 && info.prev_alpha==127,"Original slide layout/fade");
        for(int frame=0;frame<6;++frame)menu_list_idle(&list);
        input.pressed=0x1000;check(poll()==-2,"List cancel");
        input.pressed=0xa0;check(poll()==-1 && list.selected==0,"Opposing directions changed selection");
        check(sounds==2,"List navigation sound events");
        char title[]="Transmission",automatic[]="Automatic",manual[]="Manual";
        Choice choice{title,{automatic,manual},0,0};unsigned short pad[5]{};
        choice_open_first_gtos(&choice);pad[2]=0x6020;
        check(menu.invoke([&]{return choice_input_gtos(&choice,pad);})==-1 && choice.selected==0,"Choice accepted while opening");
        auto clear=[&]{const std::uint32_t packet[]={0x60000000,0,0x00f00140};renderer.submit(packet);};
        for(int frame=0;frame<12;++frame){clear();menu.render([&]{choice_draw(0,&choice,160,160,255,0,0,0);});}
        check(choice.countdown==0,"Choice slide duration");
        check(menu.invoke([&]{return choice_input_gtos(&choice,pad);})==1,"Choice selection/confirmation");
        pad[2]=0x1000;check(menu.invoke([&]{return choice_input_gtos(&choice,pad);})==-2,"Choice cancellation");
        choice_restart_slide(&choice);check(choice.selected==1 && choice.countdown==12,"Choice restart lost selection");
        choice.countdown=0;clear();menu.render([&]{menu_list_draw(&info,0,&list,160,80,255,1);choice_draw(0,&choice,160,160,255,0,0,0);});
        check(renderer.pixel(64,160)!=0 && renderer.pixel(255,175)!=0,"Choice outline missing");
        if(argc>1){Platform platform("Original selection widgets");platform.present(renderer.read_display(0,0,320,240));platform.save_frame(argv[1]);}
        std::cout<<"PASS: original car list and choice input, transitions, layout, drawing and sound events.\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
