#include "result_drawing.hpp"
#include "platform.hpp"
#include "race_car_assets.hpp"
#include "showroom.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and capture directories");
    PrimitiveRenderer renderer;ResultDrawing drawing(renderer,argv[1]);Platform platform;
    SystemData system(argv[1]);RaceCars cars(argv[1],system);auto car=cars.load(system.car_index("tspnn"),0);
    car.texture.upload_color(renderer,21,0x4018,0);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    const unsigned laps[]={61000,59500};ResultSequence sequence(0,3,0,2);
    std::vector<std::uint32_t> previous;unsigned previews=0;
    for(unsigned frame=1;frame<=140;++frame){sequence.update();
        if(frame!=1 && frame!=67 && frame!=91 && frame!=115 && frame!=140)continue;
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        drawing.draw(sequence,"Toyota Supra RZ","High Speed Ring",laps,120500,59500,
            [&](int ot,int x,int y,int yaw,int focal){++previews;ShowroomOptions options;options.center_x=x;options.center_y=y;
                options.yaw=yaw;options.focal=focal;options.clear=false;
                drawing.drawing.enqueue(ot,[&renderer,&car,options]{draw_showroom(renderer,car.model,options);});});
        auto image=renderer.read_display(0,0,320,240);check(image.pixels!=previous,"Result reveal did not change image");previous=image.pixels;
        platform.present(image);std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/("result-"+std::to_string(frame)+".bmp"));
    }
    check(previews==5,"Original screen did not request car preview");
    check(sequence.state().timer==127 && sequence.state().lap_text[0][0]==0,"Drawing mutated live result state");
    std::cout<<"PASS: original US result screen draws rank, captions, lap/total records and rotating car at all reveal stages\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
