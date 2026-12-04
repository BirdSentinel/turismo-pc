#include "chart_drawing.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
int main(int argc,char** argv){try{
    if(argc!=3)throw std::runtime_error("Need data/output");Platform platform;CarDatabase db(argv[1]);
    PrimitiveRenderer gpu;MenuRenderer menu(gpu,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));ChartDrawing drawing(argv[1]);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);gpu.submit({&clip,1});
    auto charts=car_charts(db,db.settings("tspnn",0));std::filesystem::create_directories(argv[2]);
    auto capture=[&](const char* name){auto img=gpu.read_display(0,0,320,240);unsigned lit=0;for(auto p:img.pixels)if(p&0xffffff)++lit;
        if(lit<300)throw std::runtime_error("Empty chart");platform.present(img);platform.save_frame(std::filesystem::path(argv[2])/name);return img.pixels;};
    auto clear=[&]{const std::uint32_t packet[]={0x60000000,0,320|(240<<16)};gpu.submit(packet);};
    clear();drawing.dyno(menu,charts);capture("dyno.bmp");
    clear();drawing.gears(menu,charts);auto normal=capture("gears.bmp");
    clear();drawing.gears(menu,charts,1);auto selected=capture("gear-selected.bmp");
    if(normal==selected)throw std::runtime_error("Selected gear not highlighted");
    std::cout<<"PASS: original US dyno/gear rendering and selected-gear annotations at 320x240\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
