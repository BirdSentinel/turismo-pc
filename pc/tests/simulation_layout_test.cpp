#include "simulation_layout.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SimulationResources resources(argv[1]);
    check(SimulationLayout::widget_type("list_garage")==11,"Case-insensitive garage widget");
    check(SimulationLayout::widget_type("CAR_NOW")==12 && SimulationLayout::widget_type("CAR_SELECT")==13,"Preview widgets");
    check(SimulationLayout::widget_type("CARSPEC_PERFORM")==0,"Disabled spec widget");
    check(SimulationLayout::widget_type("GTF-HIFI.HTM")==0 && SimulationLayout::widget_type("GTF-HIFI.HTM",{false,false})==56,"HiFi unlock");
    check(SimulationLayout::widget_type("CARSPEC_2",{true})==0 && SimulationLayout::widget_type("CARSPEC_2")==56,"Car spec visibility");
    check(SimulationLayout::widget_type("cchdegn")==0 && SimulationLayout::widget_type("ccn000n")==56,"Original US car-code exception");
    SimulationLayout garage(resources.page("garage.htm"));
    bool list=false;for(const auto& widget:garage.widgets)if(widget.type==11)list=true;check(list,"Garage list missing");
    for(const auto& link:garage.links)check(link.target!="LIST_GARAGE" && link.target!="CAR_NOW","Widget name leaked into page links");
    auto g=resources.page("garage.htm").areas[0].coordinates;
    check(garage.link_at((g[0]+g[2])/2,(g[1]+g[3])/2)=="LIST_MODE2","Garage list activation link");
    SimulationLayout home(resources.page("home.htm"));check(home.link_at(163,301)=="GARAGE.HTM","Home garage navigation");
    const SimulationNavRect widget_rect{1,2,3,4};auto nav=home.navigation({&widget_rect,1});
    check(nav.size()==home.links.size()+1 && nav[0].x==1 && nav[1].x==113,"Widget focus ordering");
    SimulationPage repeated;repeated.areas={{1,{0,0,10,10},"same","a.htm"},{1,{0,0,20,20},"next","b.htm"},{1,{0,0,30,30},"same","c.htm"}};
    SimulationLayout ordered(repeated);check(ordered.links[1].target=="b.htm" && ordered.link_at(15,15)=="b.htm","Repeated map name changed hit-test priority");
    unsigned links=0,widgets=0;for(const auto& name:resources.names()){
        auto page=resources.page(name);SimulationLayout layout(page);links+=layout.links.size();widgets+=layout.widgets.size();
        check(layout.navigation().size()==layout.links.size(),"Static navigation count");
        for(const auto& link:layout.links)check(link.target=="LIST_MODE1" || link.target=="LIST_MODE2" || SimulationLayout::widget_type(link.target)==56,"Non-actionable box in navigation");
    }
    std::cout<<"PASS: original US widget classifier, locked/hidden links, garage list activation, model display exclusion and widget-first navigation; "<<links<<" links and "<<widgets<<" widgets across 1043 pages\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
