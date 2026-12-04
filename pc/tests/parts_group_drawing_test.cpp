#include "setup_drawing.hpp"
#include "owned_part_choices.hpp"
#include "platform.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;PrimitiveRenderer renderer;SetupDrawing drawing(renderer,argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    Bytes state(46048);SimulationState inventory(state);inventory.enter();std::fill_n(state.begin()+10092,1064,255);
    std::filesystem::create_directories(argv[2]);unsigned frames=0;constexpr unsigned counts[]={6,3,4,2};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    for(unsigned variant=0;variant<2;++variant){auto car=db.settings("tspnn",0);
        if(variant)for(unsigned type:{34u,16u,17u,33u,31u,32u,20u,35u,27u,23u,22u,18u,29u,26u,24u}){
            auto choices=owned_part_choices(db,inventory,car,type);for(unsigned i=choices.size();i>1;--i)if(choices[i-1].enabled){check(fit_owned_part(db,inventory,car,type,i-1),"Fit group fixture");break;}}
        auto original=car;PartsNavigation navigation;
        for(unsigned group=0;group<4;++group){if(group)navigation.update(0x40);
            for(unsigned row=0;row<=counts[group];++row){if(row==1)navigation.update(0x4000);else if(row>1)navigation.update(0x40);
                for(unsigned frame=0;frame<17;++frame){const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw_parts(navigation,db,car,frame);
                    check(car==original && navigation.group()==group && navigation.in_page()==(row!=0) && (!row || navigation.selected()==row-1),"Parts drawing changed car/navigation");
                    auto image=renderer.read_display(0,0,320,240);platform.present(image);++frames;
                    if(frame==8 && row<=1)platform.save_frame(std::filesystem::path(argv[2])/("group-"+std::to_string(variant)+"-"+std::to_string(group)+"-"+std::to_string(row)+".bmp"));
                }
            }navigation.update(0x1000);
        }
    }
    check(frames==646,"Incomplete group/pulse coverage");
    std::cout<<"PASS: "<<frames<<" original parts group frames, stock/fitted values, four icon groups, all 15 rows, help, pulse and state isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
