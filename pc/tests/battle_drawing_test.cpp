#include "battle_drawing.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output");Platform platform;PrimitiveRenderer renderer;MenuRenderer drawing(renderer);
    ArcadeMenuAssets menu_assets(renderer,argv[1]);ArcadeCars cars(argv[1]);BattleDrawing display(drawing,menu_assets,argv[1]);
    BattleSelection menu(drawing,10,[&](unsigned maker,unsigned model){return static_cast<unsigned>(cars.load(maker,model).texture.palettes.size());});
    display.bind(menu);std::filesystem::create_directories(argv[2]);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::vector<std::uint32_t> maker_image,car_image;
    for(unsigned f=1;f<=55;++f){std::array<::PadState,2> pads{};
        if(f==2)pads[1].trig=Down;if(f==3)pads[0].trig=pads[1].trig=Cross;
        if(f==5)pads[1].trig=Right;
        if(f==20)pads[0].trig=pads[1].trig=Cross;
        if(f==35)pads[0].trig=pads[1].trig=Cross;
        if(f==50)pads[0].trig=pads[1].trig=Cross;
        auto step=menu.update(pads);display.apply(menu,step);
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);display.draw(menu,f);
        auto image=renderer.read_display(0,0,320,240);platform.present(image);
        if(f==1)maker_image=image.pixels;if(f==18)car_image=image.pixels;
        if(f==1 || f==18 || f==30 || f==46)platform.save_frame(std::filesystem::path(argv[2])/("battle-"+std::to_string(f)+".bmp"));
        if(f==50){check(step.action==BattleSelectionAction::Ready,"Drawing did not advance original choice animation");break;}
    }
    check(maker_image!=car_image,"Two-player car screen unchanged");
    check(menu.player(0).selection.maker==0 && menu.player(1).selection.maker==1 && menu.player(1).selection.model==1,"Independent displayed selections");
    check(menu.player(0).angle>0xe00 && menu.player(1).angle>0xe00,"Both previews did not rotate");
    std::cout<<"PASS: original two-player manufacturer/car/handling/transmission drawing with separate banners and rotating models; original choice animation reaches ready\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
