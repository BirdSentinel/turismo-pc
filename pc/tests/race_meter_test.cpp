#include "race_hud.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");CarDatabase database(argv[1]);
    PrimitiveRenderer renderer;RaceHud hud(renderer,argv[1]);RaceTiming timing(30,2,false);
    CarSlot car{};car.phys.lap=1;car.phys.gear=1;car.phys.clutch_state=1;
    auto draw=[&]{const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);hud.draw(car,timing,2);};
    unsigned total=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=database.row_count(group);++id){
        auto row=database.row(group,id);CarSettings settings{};std::copy_n(row.begin(),96,settings.begin());
        if(!(settings[0] || (settings[1]&15)))continue;
        auto spec=database.specification(settings);hud.configure_meter(spec);
        car.phys.rpm=0;draw();auto idle=renderer.read_display(238,150,82,48);
        car.phys.rpm=spec[50]*100;draw();auto redline=renderer.read_display(238,150,82,48);
        check(idle.pixels!=redline.pixels,"RPM needle failed to move");++total;
    }
    car.phys.speedometer=123;draw();auto forward=renderer.read_display(264,198,45,17);
    car.phys.speedometer=-123;draw();check(forward.pixels==renderer.read_display(264,198,45,17).pixels,"Reverse speed must be absolute");
    car.phys.speedometer=42;draw();check(forward.pixels!=renderer.read_display(264,198,45,17).pixels,"Speed digits failed to change");
    car.phys.gear=0;draw();auto reverse=renderer.read_display(285,178,17,17);
    car.phys.gear=1;draw();check(reverse.pixels!=renderer.read_display(285,178,17,17).pixels,"Reverse and first gear are identical");
    auto engaged=renderer.read_display(285,178,17,17);car.phys.clutch_state=0;draw();
    check(engaged.pixels!=renderer.read_display(285,178,17,17).pixels,"Clutch state must dim gear");
    std::cout<<"PASS: "<<total<<" tachometer configurations, RPM sweep, speed sign, reverse/forward gear and clutch tint\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
