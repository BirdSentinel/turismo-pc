#include "prize_menu.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;PrimitiveRenderer renderer;PrizeDrawing drawing(renderer,argv[1]);
    std::filesystem::create_directories(argv[2]);unsigned cases=0;
    for(bool final:{false,true})for(unsigned rank=0;rank<6;++rank)for(unsigned flags=0;flags<4;++flags)for(unsigned amount:{0u,100u,300000u,2000000000u}){
        PrizeMenu menu(final,rank,amount,2000000000u,flags);bool counted=false;
        for(unsigned frame=0;frame<200;++frame){auto phase=menu.state().phase;auto step=menu.update(phase==130?0x1000:0,0);
            if(phase==130 && menu.state().phase==131){check(menu.state().remaining==0 && step.sounds==std::vector<unsigned>{33},"Credit count completion");counted=true;}
            if(menu.state().phase==170)break;
        }
        check(counted && menu.state().phase==170,"Prize sequence did not reach prompt");
        check(menu.update(0x10).destination==PrizeDestination::None,"D-pad incorrectly accepted prompt");
        auto step=menu.update(0x4000);auto expected=flags&1?PrizeDestination::Congratulations:flags&2?PrizeDestination::CarAward:PrizeDestination::Exit;
        check(step.destination==expected && step.sounds==std::vector<unsigned>{4},"Prize destination/sound");check(menu.update().destination==expected,"Prize destination not retained");++cases;
    }
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    for(unsigned example=0;example<3;++example){PrizeMenu menu(example!=0,example==1?3:0,3000,13000,example==2?3:0);
        for(unsigned frame=1;frame<200;++frame){menu.update(menu.state().phase==130?0x1000:0);
            if(menu.state().phase==170){const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw(menu,frame);
                platform.present(renderer.read_display(0,0,320,240));platform.save_frame(std::filesystem::path(argv[2])/("prize-"+std::to_string(example)+".bmp"));break;}}
    }
    PrizeMenu normal(true,0,100000,100000),fast(true,0,100000,100000);
    for(unsigned frame=0;frame<160;++frame){normal.update();fast.update(0,0x4000);}check(fast.state().remaining<normal.state().remaining,"Held confirm did not accelerate counting");
    std::cout<<"PASS: "<<cases<<" original prize animations, countdown skip/acceleration, destination routing and three original credit layouts\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
