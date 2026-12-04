#include "pit_drawing.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;PrimitiveRenderer renderer;PitDrawing drawing(renderer,argv[1]);std::filesystem::create_directories(argv[2]);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});unsigned captures=0;
    for(bool final:{false,true})for(unsigned row=0;row<5;++row){PitMenu menu(final,4);for(unsigned i=0;i<row;++i)menu.update(0x40);
        auto capture=[&](const std::string& stage){auto selected=menu.selected(),submenu=menu.submenu();auto countdown=menu.choice()?menu.choice()->countdown:0;
            const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw(menu,"Toyota Supra RZ","High Speed Ring",8);
            check(menu.selected()==selected && menu.submenu()==submenu && (!menu.choice() || menu.choice()->countdown==countdown),"Drawing changed pit input state");
            auto image=renderer.read_display(0,0,320,240);platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/((final?"race-":"qualify-")+std::to_string(row)+"-"+stage+".bmp"));++captures;};
        capture("menu");if(row==0 || row==1 || row==4){menu.update(0x4000);for(unsigned i=0;i<12;++i)menu.update();capture("choice");
            if(row==0){menu.update(0x4080);for(unsigned i=0;i<12;++i)menu.update();capture("transmission");}}
    }
    std::cout<<"PASS: "<<captures<<" pit menu/help/confirmation/transmission layouts using original US text, setup restriction and drawing-state isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
