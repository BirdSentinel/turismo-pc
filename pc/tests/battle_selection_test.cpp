#include "battle_selection.hpp"
#include "car_assets.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" void choice_draw(int,Choice*,int,int,int,int,int,int);
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");PrimitiveRenderer renderer;MenuRenderer drawing(renderer);ArcadeCars cars(argv[1]);
    auto colors=[&](unsigned maker,unsigned model){return static_cast<unsigned>(cars.load(maker,model).texture.palettes.size());};
    BattleSelection menu(drawing,6,colors);
    for(unsigned i=0;i<2;++i){auto& p=menu.player(i);
        p.handling={const_cast<char*>("Handling"),{const_cast<char*>("Grip"),const_cast<char*>("Drift")},0,0};
        p.gear={const_cast<char*>("Transmission"),{const_cast<char*>("AT"),const_cast<char*>("MT")},0,0};}
    auto frame=[&](unsigned first=0,unsigned second=0){std::array<::PadState,2> pads{};pads[0].trig=first;pads[1].trig=second;
        auto step=menu.update(pads);
        drawing.render([&]{for(unsigned i=0;i<2;++i){auto& p=menu.player(i);
            if(p.step==2)choice_draw(0,&p.handling,160,50+i*100,255,1,1,0);
            if(p.step==24)choice_draw(0,&p.gear,160,50+i*100,255,1,1,0);}});return step;};
    frame(Down);check(menu.player(0).makers.selected==1 && menu.player(1).makers.selected==0,"Independent manufacturer cursors");
    auto step=frame(Cross,Cross);check(step.banners.size()==2 && step.banners[0].slot==0 && step.banners[1].slot==2,"Independent banner banks");
    check(step.banners[0].initialize_stats && step.banners[1].initialize_stats,"Manufacturer entry must reset stat animation");
    check(menu.player(0).step==1 && menu.player(1).step==1,"Manufacturer confirmation");
    check(menu.player(0).selection.maker==1 && menu.player(1).selection.maker==0,"Manufacturer handoff");
    step=frame(Right);check(step.banners.size()==1 && !step.banners[0].initialize_stats,"Car change reset all stat animations");
    check(menu.player(0).cars.selected==1 && menu.player(0).image_slot==1 && menu.player(1).image_slot==2,"Independent car selection/slot");
    for(unsigned i=0;i<12;++i)frame();
    auto previous=menu.player(1).color;frame(0,Down);
    check(menu.player(1).color==(previous+1)%menu.player(1).color_count,"Player two paint selection");
    frame(Cross,Cross);check(menu.player(0).step==2 && menu.player(1).step==2,"Handling stage");
    frame(Cross,Cross);check(menu.player(0).step==2,"Choice slide accepted premature confirm");
    for(unsigned i=0;i<12;++i)frame();frame(Right,Left);frame(Cross,Cross);
    check(menu.player(0).selection.handling==1 && menu.player(1).selection.handling==0,"Independent handling settings");
    for(unsigned i=0;i<12;++i)frame();frame(Left,Right);frame(Cross);
    check(menu.player(0).step==25 && menu.player(1).step==24,"One ready player advanced both players");
    frame(Triangle);check(menu.player(0).step==24,"Ready player cannot cancel");
    for(unsigned i=0;i<12;++i)frame();step=frame(Cross,Cross);
    check(step.action==BattleSelectionAction::Ready,"Both players did not become ready");
    check(menu.player(0).selection.gear==0 && menu.player(1).selection.gear==1,"Independent transmission settings");
    check(menu.player(0).step==3 && menu.player(1).step==3,"Course-return state");
    frame();frame();check(menu.player(0).step==24 && menu.player(1).step==24,"Return from course selection");
    BattleSelection cancelled(drawing,6,colors);std::array<::PadState,2> pads{};pads[1].trig=Triangle;
    check(cancelled.update(pads).action==BattleSelectionAction::Back,"Player two cannot leave manufacturer selection");
    check(menu.player(0).selection.maker==1,"Menu instances share state");
    std::cout<<"PASS: original two-player selection: independent manufacturers, cars, paint, handling/transmission, slide gating, ready cancellation and course return\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
