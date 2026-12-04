#include "race_hud.hpp"
#include "generated/native/wheel_icon.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
unsigned color(int index){
    int r=0,g=0,b=0;
    if(index>=-63 && index<0){g=255+4*index;b=-4*index;}
    else if(index>=0 && index<64){r=4*index;g=255;}
    else if(index>=64){r=255;g=511-4*index;}
    auto expand=[](int value){int q=value/8;return (q<<3)|(q>>2);};
    return 0xff000000u|(expand(r)<<16)|(expand(g)<<8)|expand(b);
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;std::filesystem::create_directories(argv[2]);
    auto icon=decode_tim(unpack_gtzip(wheel_icon_tim),0,true);
    check(icon.width==16 && icon.height==26,"Wrong original tire icon dimensions");
    PrimitiveRenderer renderer;RaceHud hud(renderer,argv[1]);RaceTiming timing(30,60,false);CarSlot car{};car.phys.lap=1;
    auto draw=[&](unsigned view){const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        if(view<2)hud.draw(car,timing,60,false,0,view==1);else hud.draw_split(car,timing,60,view-2);
    };
    unsigned cases=0;
    for(unsigned view=1;view<4;++view)for(int index=-128;index<=128;++index){
        for(unsigned i=0;i<4;++i)car.phys.w[i].temperature_index=index==128?std::array<int,4>{-63,0,63,127}[i]:index;
        draw(view);int x=view==1?216:16,y=view==1?192:view==2?72:84;
        auto actual=renderer.read_display(x,y,16,26);
        for(int row=0;row<26;++row)for(int col=0;col<16;++col){
            unsigned expected=icon.pixels[row*16+col];expected=(expected>>24)?expected|0xff000000u:0xff000000u;
            for(unsigned wheel=0;wheel<4;++wheel){int left=wheel%2?12:1,top=wheel/2?17:2;
                if(col>=left && col<left+3 && row>=top && row<top+7)expected=color(car.phys.w[wheel].temperature_index);}
            check(actual.pixels[row*16+col]==expected,"Tire icon texture, bar extent, wheel order or temperature color mismatch");
        }
        if(index==128){platform.present(renderer.read_display(0,0,320,240));platform.save_frame(std::filesystem::path(argv[2])/("tires-"+std::to_string(view)+".bmp"));}
        ++cases;
    }
    draw(0);auto hidden=renderer.read_display(216,192,16,26);
    for(auto pixel:hidden.pixels)check(pixel==0xff000000u,"Tires shown in an ordinary single-screen race");
    std::cout<<"PASS: "<<cases<<" full tire-icon images: all signed temperature indices, four independent wheel states, endurance and both Battle positions, ordinary-race exclusion\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
