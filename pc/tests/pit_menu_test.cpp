#include "pit_menu.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void wait(PitMenu& menu){for(unsigned i=0;i<12;++i)menu.update();}
void row(PitMenu& menu,unsigned target){while(menu.selected()!=target)menu.update(0x40);}
int main(){try{
    unsigned cases=0;
    for(unsigned series=0;series<22;++series)for(bool final:{false,true}){
        PitMenu start(final,series,1);check(start.update(0x4000).action==PitAction::None && start.submenu()==1 && start.choice()->selected==1,"Start confirmation must default to No");
        check(start.update(0x4080).action==PitAction::None && start.submenu()==1,"Choice accepted during slide");wait(start);
        start.update(0x4000);check(start.submenu()==0,"No did not cancel start");start.update(0x4000);wait(start);start.update(0x4080);
        check(start.submenu()==2 && start.choice()->selected==0,"Start did not open AT/MT choice");wait(start);
        check(start.update(0x4020).action==(final?PitAction::StartFinal:PitAction::StartQualifying) && start.transmission()==1,"Start/MT route");
        PitMenu practice(final,series,1);row(practice,1);practice.update(0x4000);wait(practice);
        check(practice.update(0x4000).action==PitAction::Practice && practice.transmission()==0,"Practice/AT route");
        PitMenu setup(final,series);row(setup,2);auto step=setup.update(0x4000);
        check(step.action==(series==4?PitAction::None:PitAction::Setup),"Original event setup restriction");if(series==4)check(step.sounds==std::vector<unsigned>{6},"Restricted setup sound");
        row(setup,3);check(setup.update(0x4000).action==PitAction::Grid,"Grid route");
        PitMenu exit(final,series);row(exit,4);exit.update(0x4000);wait(exit);exit.update(0x1000);check(exit.submenu()==0,"Exit dialog cancel");
        exit.update(0x1000);check(exit.submenu()==4 && exit.choice()->selected==1,"Triangle must open default-No exit confirmation");wait(exit);
        check(exit.update(0x4080).action==(final?PitAction::Exit:PitAction::SkipQualifying),"Skip/exit confirmation route");++cases;
    }
    PitMenu a(false,0),b(true,1);a.update(0x4000);b.update(0x40);check(a.submenu()==1 && a.selected()==0 && b.submenu()==0 && b.selected()==1,"Pit menu instance isolation");
    std::cout<<"PASS: "<<cases<<" original qualifying/final pit workflows, confirmations, slide input gates, AT/MT, practice, setup restrictions and grid\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
