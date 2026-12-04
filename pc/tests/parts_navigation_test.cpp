#include "parts_navigation.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    constexpr unsigned counts[]={6,3,4,2},offsets[]={0,6,9,13},types[]={34,16,17,33,31,32,20,35,27,23,22,18,29,26,24};
    unsigned routes=0;std::set<unsigned> opened;
    for(unsigned group=0;group<4;++group)for(bool enter_right:{false,true})for(bool repeated:{false,true}){
        PartsNavigation nav;for(unsigned i=0;i<group;++i)nav.update(0x40);
        auto entered=nav.update(enter_right?0x20:0x4000);check(nav.group()==group && nav.selected()==0 && nav.in_page() && entered.sounds==std::vector<unsigned>{5},"Enter parts group");
        for(unsigned row=0;row<counts[group];++row){check(nav.selected()==row && nav.category()==types[offsets[group]+row],"Parts group/category order");
            auto result=nav.update(0x4000);check(result.action==PartsNavigationAction::Open && result.category==nav.category() && result.sounds==std::vector<unsigned>{4},"Wrong part-list route");
            check(nav.in_page() && nav.selected()==row,"Opening list lost parent selection");opened.insert(*result.category);++routes;
            if(repeated)nav.update(0,0x40);else nav.update(0x40);
        }
        check(nav.selected()==0,"Parts rows must wrap");nav.update(0x10);check(nav.selected()==counts[group]-1,"Reverse parts row wrap");
        auto back=nav.update(0x80);check(!nav.in_page() && nav.group()==group && back.sounds==std::vector<unsigned>{3},"Back from parts rows");
        auto setup=nav.update(0x400);check(setup.action==PartsNavigationAction::Setup && setup.sounds==std::vector<unsigned>{1},"L1 to setup from icons");
        nav.update(0x4000);setup=nav.update(0x400);check(!nav.in_page() && setup.action==PartsNavigationAction::Setup,"L1 to setup from rows");
        check(nav.update(0x1000).action==PartsNavigationAction::Back,"Parts back to pit");
    }
    PartsNavigation nav;for(unsigned i=0;i<8;++i)nav.update(0x40);check(nav.group()==3,"Parts icon upper clamp");
    for(unsigned i=0;i<8;++i)nav.update(0,0x10);check(nav.group()==0,"Parts icon lower clamp");
    nav.update(0x5000);check(nav.in_page(),"Icon confirm priority");nav.update(0x5000);check(!nav.in_page(),"Page cancel priority");
    nav.update(0x4000);check(nav.update(0x480).action==PartsNavigationAction::Setup && !nav.in_page(),"Setup shoulder priority over left");
    check(opened.size()==15 && routes==60,"Incomplete part routes");
    std::cout<<"PASS: "<<routes<<" original parts-navigation routes, all four groups/15 categories, wrap/clamp, pressed/repeated input, return selection, sounds and setup/back priority\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
