#include "simulation_spec.hpp"
#include "simulation_parts.hpp"
#include "simulation_resources.hpp"
#include "platform.hpp"
#include <optional>
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
int main(int argc,char** argv){try{
    if(argc<2)throw std::runtime_error("Need data");std::filesystem::path data(argv[1]);CarDatabase database(data);auto notices=Archive(read_file(data/"MESSAGES.DAT")).extract(12);
    std::optional<SimulationFittedParts> populated;
    unsigned count=0,rotary=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=database.row_count(group);++id){
        auto row=database.row(group,id);CarSettings car{};std::copy_n(row.begin(),96,car.begin());if(!(car[0] || (car[1]&15)))continue;
        SimulationSpec page(database,car,notices);
        SimulationFittedParts parts(database,car,notices);
        if(!populated || populated->rows.size()<parts.rows.size())populated=parts;
        for(const auto& part:parts.rows)if(part.text.empty())throw std::runtime_error("Empty fitted part name");
        for(unsigned i=0;i<16;++i)if(page.labels[i].empty() || page.values[i].empty())throw std::runtime_error("Empty specification row");
        if(page.values[7].find("rpm")==std::string::npos || page.values[8].find("lb.ft/")==std::string::npos)throw std::runtime_error("Wrong US power/torque units");
        rotary+=page.values[13].find("cu.inx")!=std::string::npos;++count;
    }
    if(count!=803 || !rotary)throw std::runtime_error("Incomplete specification catalog");
    bool rejected=false;try{SimulationSpec malformed(database,database.settings("hprvn",1),std::span(notices).first(500));}catch(const std::invalid_argument&){rejected=true;}
    if(!rejected)throw std::runtime_error("Truncated labels accepted");
    if(!populated || populated->rows.size()<15)throw std::runtime_error("No populated two-column parts fixture");
    if(argc>2){
        Platform platform;PrimitiveRenderer renderer;SimulationFont font(renderer);SimulationResources resources(data);
        auto background=resources.background(resources.page("car-spec2.htm").background);std::vector<std::uint16_t> pixels;
        for(auto p:background.pixels)pixels.push_back(((p>>19)&31)|((p>>6)&992)|((p<<7)&31744));renderer.upload(0,0,640,480,pixels);
        populated->draw(font);platform.present(renderer.read_display(0,0,640,480));platform.save_frame(argv[2]);
    }
    std::cout<<"PASS: "<<count<<" complete 16-row specification pages including "<<rotary<<" rotary configurations, original US labels and malformed-label rejection\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
