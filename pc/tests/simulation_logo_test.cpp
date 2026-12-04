#include "simulation_logo.hpp"
#include "car_database.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
int main(int argc,char** argv){try{
    if(argc!=2)throw std::runtime_error("Need data");
    SimulationResources resources(argv[1]);CarDatabase database{std::filesystem::path(argv[1])};
    PrimitiveRenderer renderer;SimulationLogo logo(renderer,resources);unsigned checked=0;
    std::vector<std::uint16_t> blank(640*480);
    for(unsigned language=0;language<2;++language)for(unsigned id=1;id<=database.row_count(13);++id){
        auto row=database.row(13,id);std::string code(reinterpret_cast<const char*>(row.data()),5);
        logo.load(code,language);auto expected=code.substr(0,4)+((language==0 && code[0]=='h')?"a.tim":".tim");
        if(!resources.has_image(expected)){
            if(!logo.filename().empty())throw std::runtime_error("Missing logo retained previous model");
            renderer.upload(0,0,640,480,blank);logo.draw(192,160);
            auto empty=renderer.read_display(192,160,256,48);
            if(std::any_of(empty.pixels.begin(),empty.pixels.end(),[](auto p){return (p&0xffffff)!=0;}))throw std::runtime_error("Missing logo drew stale texture");
            std::cout<<"Unavailable original logo: "<<expected<<'\n';continue;
        }
        if(logo.filename()!=expected)throw std::runtime_error("Wrong language logo: "+code);
        renderer.upload(0,0,640,480,blank);logo.draw(192,160);
        auto frame=renderer.read_display(192,160,256,48);
        if(std::none_of(frame.pixels.begin(),frame.pixels.end(),[](auto p){return (p&0xffffff)!=0;}))throw std::runtime_error("Invisible logo: "+code);
        // Loading the same model again must preserve the rendered result.
        logo.load(code,language);renderer.upload(0,0,640,480,blank);logo.draw(192,160);
        if(renderer.read_display(192,160,256,48).pixels!=frame.pixels)throw std::runtime_error("Unstable cached logo: "+code);
        ++checked;
    }
    std::cout<<"PASS: "<<checked<<" model/language logos load and render, including cached redraws\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
