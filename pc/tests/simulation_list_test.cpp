#include "simulation_list.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    SimulationList list;list.reset({100,80,400,95},20,0);check(list.active(),"Nonempty garage auto focus");
    check(list.input(0x10).sound==6 && list.selected()==0,"Top boundary");
    for(int i=0;i<4;++i)list.input(0x40);check(list.selected()==4 && list.row_y(4)==145,"Scroll selected row fully into view");
    list.input(0x800);check(list.selected()==7,"R1 page down");list.input(0x100);check(list.selected()==4,"L2 page up");
    for(int i=0;i<30;++i)list.input(0x40);check(list.selected()==19 && list.input(0x40).sound==6,"Bottom boundary");
    check(list.input(0x80).action==SimulationListAction::Leave && !list.active(),"Left deactivates list");
    check(list.input(0x10).action==SimulationListAction::None && list.selected()==19,"Inactive list input");
    list.activate();check(list.input(0x4000).action==SimulationListAction::Confirm && !list.active(),"Confirm selected car");
    list.activate();check(list.input(0x1000).action==SimulationListAction::Back && !list.active(),"Cancel returns to back page");
    list.reset({100,80,400,95},0);check(!list.active() && !list.activate(),"Empty list focus");
    list.reset({100,80,400,95},100,99);check(list.selected()==99 && list.row_y(99)==145,"Saved selection visible");
    std::cout<<"PASS: original list event C, automatic focus, 30px rows, page steps, limits, leave/confirm/back and empty garage\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
