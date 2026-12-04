#include "setup_sliders.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    unsigned cases=0;
    for(auto bounds:std::vector<std::pair<short,short>>{{0,0},{1,10},{20,200},{500,6000},{-100,100}}){
        auto [low,high]=bounds;
        for(short initial:{low,static_cast<short>((int(low)+high)/2),high}){
            for(unsigned command=0;command<6;++command){SetupSliders menu({{"Front",low,high,initial}});
                std::uint16_t pressed=command==0?0x80:command==1?0x20:0;
                std::uint16_t held=command==2?0x400:command==3?0x800:command==4?0x480:command==5?0x820:0;
                int delta=command==0 || command==2?-1:command==1 || command==3?1:command==4?-10:10;
                auto result=menu.update(pressed,held);int expected=std::max<int>(low,std::min<int>(high,initial+delta));
                check(menu.values()[0].value==expected && result.action==SetupSliderAction::None && result.sounds.empty(),"Original fine/held/coarse adjustment");++cases;
            }
        }
    }
    SetupSliders list({{"Fixed",2,2,2},{"Spring Front",20,200,50,1,0x11},{"Spring Rear",20,200,70,1,0x11},
        {"4th",500,6000,1000,3},{"5th",500,6000,900,3},{"6th",500,6000,800,3},{"7th",500,6000,700,3},{"Final",500,6000,4000,3}});
    list.update(0x20);check(list.values()[0].value==2,"Fixed slider changed");
    list.update(0x40);check(list.selected()==1,"Move to second slider");list.update(0,0,0x20);check(list.values()[1].value==51,"Repeated adjustment");
    // At a bound, an attempted horizontal change still suppresses row movement.
    for(unsigned i=0;i<30;++i)list.update(0,0x820);
    list.update(0x40,0x800);check(list.selected()==1 && list.values()[1].value==200,"Boundary change moved cursor");
    for(unsigned i=0;i<20;++i)list.update(0x40);check(list.selected()==7,"Cursor did not clamp at last gear");
    for(unsigned i=0;i<20;++i)list.update(0,0,0x10);check(list.selected()==0,"Repeated cursor did not clamp at first row");
    for(auto button:{0x2000,0x4000,0x6000,0xf000}){auto result=list.update(button);check(result.action==SetupSliderAction::Apply && result.sounds==std::vector<unsigned>{4},"Apply buttons/precedence/sound");}
    for(auto button:{0x1000,0x8000,0x9000}){auto result=list.update(button);check(result.action==SetupSliderAction::Cancel && result.sounds==std::vector<unsigned>{2},"Cancel buttons/sound");}
    SetupSliders a({{"A",0,10,2}}),b({{"B",0,10,7}});a.update(0x20);b.update(0x80);
    check(a.values()[0].value==3 && b.values()[0].value==6 && std::string(a.values()[0].label)=="A","Slider instance isolation");
    for(auto values:std::vector<std::vector<SetupSliderValue>>{{},{{"Invalid",2,1,1}},{{"Invalid",0,1,2}}}){
        bool rejected=false;try{SetupSliders invalid(values);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid setup accepted");}
    std::cout<<"PASS: "<<cases<<" original setting-slider adjustments, fine/coarse/held/repeated input, fixed ranges, eight-row navigation, apply/cancel sounds and instance isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
