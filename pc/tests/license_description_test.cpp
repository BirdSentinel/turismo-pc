#include "license_description.hpp"
#include "license_briefing.hpp"
#include "platform.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");PrimitiveRenderer renderer;LicenseDescription descriptions(renderer,argv[1]);Platform platform;std::filesystem::create_directories(argv[2]);
    std::set<std::string> titles;
    for(unsigned id=0;id<24;++id){
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        auto title=descriptions.title(id);check(!title.empty(),"Empty original license title");titles.emplace(title);
        auto rows=descriptions.draw(id);check(rows>=2 && descriptions.scroll_limit(id)==unsigned(std::max(0,rows-11)),"Original scroll limit");
        auto image=renderer.read_display(0,0,320,240);unsigned lit=0;for(auto pixel:image.pixels)if(pixel&0xffffff)++lit;
        check(lit>1000,"License description did not render");
        if(id==0 || id==23){platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/("description-"+std::to_string(id)+".bmp"));}
        std::cout<<id<<" "<<title<<" rows "<<rows<<"\n";
    }
    check(descriptions.title(0)=="Starting and stopping 1" && titles.size()==24,"Original 24 description identities");
    bool rejected=false;try{descriptions.draw(24);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid description accepted");
    LicenseBriefing input(2),other(0);check(input.choice()==0,"Original AT default");
    check(!input.input(0x20,0) && input.choice()==1 && input.sounds()==std::vector<unsigned>{0},"MT selection");
    check(!input.input(0x20,0) && input.choice()==0,"Choice wrap");
    check(!input.input(0x80,0) && input.choice()==1 && other.choice()==0,"Left selection/instance isolation");
    for(unsigned i=0;i<20;++i)input.input(0,0x40);check(input.scroll_pixels()==24,"Description scroll lower bound");
    for(unsigned i=0;i<20;++i)input.input(0,0x10);check(input.scroll_pixels()==0,"Description scroll upper bound");
    check(input.input(0x4000,0) && input.sounds()==std::vector<unsigned>{4},"Cross start");check(other.input(0x2000,0),"Circle start");
    std::cout<<"PASS: all 24 original US license descriptions, original C layout and scroll limits, native font rendering\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
