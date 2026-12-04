#include "menu.hpp"
#include "arcade_assets.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* message) { if(!value) throw std::runtime_error(message); }
int main(int argc,char** argv) {
    try {
        check(argc>=2,"Need data path");
        PrimitiveRenderer renderer;
        ArcadeMenuAssets assets(renderer,argv[1]);
        auto& menu=assets.quick;
        auto* items=menu.items;
        MenuRenderer menus(renderer);
        const std::uint32_t clip=0xe4000000u|319|(239<<10);
        renderer.submit({&clip,1});
        ::PadState pad{};
        std::vector<int> sounds;
        auto sound=[&](int id){sounds.push_back(id);};
        pad.trig=Up;
        check(menus.poll(menu,pad,sound)==-1 && menu.selected==5,"Original wrap-up");
        pad.trig=Down;
        check(menus.poll(menu,pad,sound)==-1 && menu.selected==0,"Original wrap-down");
        pad.trig=0; pad.rep=Down;
        check(menus.poll(menu,pad,sound)==-1 && menu.selected==1,"Original repeat");
        pad.rep=0; pad.trig=Cross;
        check(menus.poll(menu,pad,sound)==1,"Original confirm");
        items[1].flags|=0x40;
        check(menus.poll(menu,pad,sound)==-1 && sounds.back()==6,"Disabled item accepted");
        items[1].flags=0; pad.trig=Triangle;
        check(menus.poll(menu,pad,sound)==-2,"Original cancel");
        menu.selected=menu.previous=0;
        auto send=[&](std::initializer_list<std::uint32_t> p){renderer.submit({p.begin(),p.size()});};
        send({0xe10002ac}); send({0x64808080,0,0x3ff00000,0x00f00100});
        send({0xe10002ae}); send({0x64808080,256,0x3ff00000,0x00f00040});
        auto layout=menus.draw(menu,160,56,255,0);
        check(layout.idx[6]==-1 && layout.y[0]==56 && layout.y[5]==186,"Original menu layout");
        // Exercise real scrolling, including eight-frame animation completion.
        menu.rows=3; menu.previous=0; menu.selected=4;
        menus.draw(menu,160,56,255,1);
        check(menu.scroll_timer==7 && menu.scroll_direction==3,"Original scroll start");
        menu.previous=4;
        for(unsigned frame=2;frame<=8;++frame) menus.draw(menu,160,56,255,frame);
        check(menu.scroll_direction==0 && menu.scroll_timer==0,"Original scroll end");
        auto difficulty_layout=menus.draw(assets.difficulty,160,88,255,0);
        check(difficulty_layout.idx[3]==-1 && difficulty_layout.y[2]==154 && difficulty_layout.x[0]==56,"Difficulty sprite layout");
        pad.trig=Cross;
        check(menus.poll(assets.difficulty,pad)==1,"Original default normal difficulty");
        if(argc>2) {
            send({0xe10002ac}); send({0x64808080,0,0x3ff00000,0x00f00100});
            send({0xe10002ae}); send({0x64808080,256,0x3ff00000,0x00f00040});
            menu.rows=6; menu.selected=menu.previous=0;
            menus.draw(menu,160,56,255,0);
            Platform platform("Native original Arcade scroll menu");
            platform.present(renderer.read_display(0,0,320,240)); platform.save_frame(argv[2]);
        }
        for(unsigned language=1;language<6;++language) {
            ArcadeMenuAssets localized(renderer,argv[1],language);
            check(*localized.text(0x667)!=0,"Missing localized menu text");
            menus.draw(localized.quick,160,56,255,0);
            menus.draw(localized.difficulty,160,88,255,0);
        }
        std::cout<<"PASS: original Arcade strings/font/background; wrap, repeat, disabled rows, confirm, cancel and eight-frame scrolling.\n";
    } catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
}
