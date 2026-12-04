#include "quick_drawing.hpp"
#include "platform.hpp"
#include "race_car_assets.hpp"
#include "showroom.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and capture directories");
    PrimitiveRenderer renderer;QuickDrawing drawing(renderer,argv[1]);Platform platform;
    SystemData system(argv[1]);RaceCars cars(argv[1],system);auto car=cars.load(system.car_index("tspnn"),0);
    car.texture.upload_color(renderer,21,0x4018,0);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::filesystem::create_directories(argv[2]);unsigned previews=0;
    auto capture=[&](QuickMenu& menu,const std::string& name){
        const auto yaw=menu.state().car_yaw;const auto selected=menu.state().menu->selected;
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        drawing.draw(menu,"Toyota Supra RZ","ARCADE High Speed Ring",8,
            [&](int ot,int x,int y,int angle,int focal){++previews;
                check(ot==40 && x==196 && y==136 && focal==520,"Original preview placement");
                ShowroomOptions options;options.center_x=x;options.center_y=y;options.yaw=angle;
                options.focal=focal;options.clear=false;
                drawing.drawing.enqueue(ot,[&renderer,&car,options]{draw_showroom(renderer,car.model,options);});});
        check(menu.state().car_yaw==yaw && menu.state().menu->selected==selected,"Drawing changed controller state");
        auto image=renderer.read_display(0,0,320,240);platform.present(image);
        platform.save_frame(std::filesystem::path(argv[2])/(name+".bmp"));return image.pixels;
    };
    for(unsigned mode:{0u,1u,6u}){
        QuickMenu unavailable(mode,false,0),available(mode,true,0);unavailable.update();available.update();
        auto disabled=capture(unavailable,"quick-"+std::to_string(mode)+"-disabled");
        auto enabled=capture(available,"quick-"+std::to_string(mode)+"-enabled");
        check(disabled!=enabled,"Unavailable replay did not change row appearance");
        if(mode==1){
            available.update(0x40);available.update(0x40);
            auto on=capture(available,"ghost-on");available.update(0x4000);
            // Hold the preview angle fixed so only the ghost label can change.
            QuickMenu off(1,true,0,false);off.update();off.update(0x40);off.update(0x40);
            auto off_image=capture(off,"ghost-off");
            check(on!=off_image,"Ghost ON/OFF label did not change");
            check(!available.ghost_visible(),"Ghost toggle state");
        }
    }
    for(bool next:{false,true}){QuickMenu menu(3,false,0,true,false,false,{true,false,false,next});menu.update();
        capture(menu,next?"championship-next":"championship-end");}
    for(unsigned kind=0;kind<3;++kind){QuickMenu menu(5,true,kind,true,true,false,{true});menu.update();
        capture(menu,"speed-menu-"+std::to_string(kind));}
    check(previews==13,"Missing car previews");
    std::cout<<"PASS: original quick menu rendering, disabled replay rows, ghost labels and car preview placement\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
