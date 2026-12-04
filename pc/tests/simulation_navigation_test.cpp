#include "simulation_navigation.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SimulationResources resources(argv[1]);SimulationNavigation nav;
    const SimulationNavRect cross[]={{100,100,20,20},{100,0,20,20},{200,100,20,20},{100,200,20,20},{0,100,20,20}};
    nav.set_rectangles(cross);check(nav.nearest(110,110)==0,"Center snap");
    for(auto [direction,index]:{std::pair{8u,1},std::pair{6u,2},std::pair{2u,3},std::pair{4u,4}}){
        nav.nearest(110,110);check(nav.navigate(direction)==index,"Directional selection");
        check(nav.x()==110 && nav.y()==110 && nav.gliding(),"Move should glide from current position");
        auto x=nav.target_x(),y=nav.target_y();for(unsigned i=0;i<32;++i)nav.tick();
        check(nav.x()==x && nav.y()==y && !nav.gliding(),"Glide termination");
    }
    check(nav.point(100,100)==0 && nav.point(119,119)==0 && nav.point(120,120)==-1,"Exclusive rectangle edges");
    SimulationArea circle{2,{10,0,30,40},"",""};nav.set_areas({&circle,1});
    check(nav.rectangles()[0].x==20 && nav.rectangles()[0].y==30 && nav.rectangles()[0].w==20,"Circle bounding rectangle");
    check(SimulationNavigation::contains(circle,40,40) && !SimulationNavigation::contains(circle,40,41),"Inclusive circle hit test");
    nav.set_rectangles({});check(nav.nearest(10,10)==-1 && nav.point(10,10)==-1,"Empty page");
    bool rejected=false;try{nav.navigate(10);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid direction accepted");
    unsigned links=0;
    for(const auto& name:resources.names()){
        auto page=resources.page(name);nav.set_areas(page.areas);
        for(unsigned i=0;i<page.areas.size();++i){auto rect=nav.rectangles()[i];auto x=rect.x+rect.w/2,y=rect.y+rect.h/2;
            if(!rect.w || !rect.h)continue;
            check(nav.nearest(x,y)>=0,"Original page snap");
            for(unsigned dir:{1u,2u,3u,4u,6u,7u,8u,9u}){nav.point(x,y);auto selected=nav.navigate(dir);check(selected<static_cast<int>(page.areas.size()),"Navigation index outside page");for(int f=0;f<32;++f)nav.tick();}
            ++links;
        }
    }
    SimulationNavigation other;other.set_rectangles(cross);other.nearest(110,110);
    auto home=resources.page("HOME.HTM");nav.set_areas(home.areas);auto garage=home.areas[0].coordinates;
    check(nav.nearest((garage[0]+garage[2])/2,(garage[1]+garage[3])/2)==0,"Home garage link focus");
    other.navigate(6);nav.tick();check(nav.focused()==0 && other.focused()==2,"Independent cursor instances");
    std::cout<<"PASS: original cursor C navigation and glide, rectangle/circle edges, empty page, instance isolation; "<<links<<" original areas in eight directions\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
