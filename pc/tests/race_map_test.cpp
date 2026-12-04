#include "race_hud.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system(argv[1]);unsigned maps=0;
    for(unsigned id=0;id<system.course_codes.size();++id){
        PrimitiveRenderer renderer;RaceCourseAssets course(argv[1],id);course.upload_textures(renderer);
        RaceHud hud(renderer,argv[1]);
        auto texture=std::find_if(course.texture_entries.begin(),course.texture_entries.end(),[](const auto& t){return t.page==6 && t.clut==0x181a && t.u==128 && t.v==0;});
        if(texture==course.texture_entries.end()){
            check(system.course_codes[id]=="end","Playable course has no original map");continue;
        }
        auto source=decode_tim(std::span(course.textures).subspan(texture->offset));
        check(source.width>=96 && source.height>=96,"Map source dimensions");
        const std::uint32_t clear[]={0x60000000,160u<<16,96u|(80u<<16)};renderer.submit(clear);
        hud.draw_map({});auto displayed=renderer.read_display(0,160,96,80);
        for(unsigned y=0;y<80;++y)for(unsigned x=0;x<96;++x)
            check(displayed.pixels[y*96+x]==source.pixels[(y+16)*source.width+x],"Map differs from original TIM crop");
        ++maps;
        std::array<CarSlot,3> cars{};for(auto& car:cars)car.flags=1;
        cars[1].world_pos[0]=100*65536;cars[1].world_pos[2]=-100*65536;
        cars[2].flags=0;cars[2].world_pos[0]=-100*65536;
        hud.draw_map(cars);
        check(renderer.pixel(47,191)==31 && renderer.pixel(48,192)==31,"Player red 2x2 marker");
        check(renderer.pixel(46,190)==0 && renderer.pixel(49,193)==0,"Player black outline");
        check(renderer.pixel(50,195)==992 && renderer.pixel(51,196)==992,"Opponent fixed-point world mapping");
        auto inactive=renderer.read_display(0,160,96,80);
        hud.draw_map(std::span(cars).first(2));
        check(inactive.pixels==renderer.read_display(0,160,96,80).pixels,"Inactive slot changed map");
        cars[1].world_pos[0]=cars[1].world_pos[2]=0;hud.draw_map(cars);
        check(renderer.pixel(47,191)==31,"Player marker must cover opponent");
    }
    check(maps==62,"Playable map coverage changed");
    std::cout<<"PASS: "<<maps<<" original map TIM crops, signed world coordinates, inactive slots, marker colors and player layering\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
