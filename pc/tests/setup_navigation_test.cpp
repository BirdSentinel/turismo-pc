#include "setup_navigation.hpp"
#include "simulation_shop.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");unsigned opens=0;constexpr unsigned counts[]={6,2,1},offsets[]={0,6,8};
    for(unsigned mask=0;mask<512;++mask)for(unsigned category=0;category<3;++category){std::array<bool,9> enabled{};
        for(unsigned i=0;i<9;++i)enabled[i]=(mask&(1u<<i))!=0;
        SetupNavigation nav(enabled);for(unsigned i=0;i<category;++i)nav.update(0x40);
        auto entered=nav.update(0x20);check(nav.in_page() && nav.category()==category && nav.selected()==0 && entered.sounds==std::vector<unsigned>{5},"Enter setup category");
        for(unsigned row=0;row<counts[category];++row){check(nav.selected()==row,"Setup row order");auto step=nav.update(0x4000);auto kind=offsets[category]+row;
            check(step.action==(enabled[kind]?SetupNavigationAction::Open:SetupNavigationAction::None),"Setup availability ignored");
            check(step.sounds==std::vector<unsigned>{enabled[kind]?4u:6u},"Setup open/disabled sound");
            if(enabled[kind]){check(step.kind==static_cast<CarSetupKind>(kind),"Wrong setup editor route");++opens;}
            nav.update(0,0x40);
        }
        check(nav.selected()==0,"Setup row navigation must wrap");auto back=nav.update(0x80);check(!nav.in_page() && back.sounds==std::vector<unsigned>{3},"Back to category icons");
        check(nav.update(0x1000).action==SetupNavigationAction::Back,"Back to pit");
        check(nav.update(0x800).action==SetupNavigationAction::ChangeParts,"Switch to parts from icons");
        nav.update(0x4000);check(nav.update(0x800).action==SetupNavigationAction::ChangeParts && !nav.in_page(),"Switch to parts from rows");
    }
    std::array<bool,9> all{};all.fill(true);SetupNavigation clamp(all);for(unsigned i=0;i<5;++i)clamp.update(0x10);check(clamp.category()==0,"Icon cursor underflow");
    for(unsigned i=0;i<5;++i)clamp.update(0,0x40);check(clamp.category()==2,"Icon cursor overflow");
    clamp.update(0x4000);check(clamp.update(0x5000).action==SetupNavigationAction::None && !clamp.in_page(),"Page cancel precedence");
    SetupNavigation refresh({});refresh.update(0x4000);check(refresh.update(0x4000).action==SetupNavigationAction::None,"Empty setup page accepted setting");
    refresh.refresh(all);check(refresh.update(0x4000).kind==CarSetupKind::SpringRate,"Changed parts did not refresh setup availability");
    CarDatabase database{std::filesystem::path(argv[1])};auto stock=database.settings("tspnn",0);unsigned stages=0;
    for(auto offer:simulation_shop_parts(database,stock,33)){auto car=simulation_part_preview(database,stock,offer);auto enabled=car_setup_enabled(database,car);auto stage=static_cast<signed char>(database.row(33,offer.id)[56]);
        check(enabled[0]==(stage==2) && enabled[1]==(stage==1 || stage==2) && enabled[2]==(stage>=0 && stage<=2) && enabled[3]==enabled[2],"Original suspension stage restrictions");
        if(stage>=0 && stage<=2)stages|=1u<<stage;
        for(unsigned kind=4;kind<9;++kind)check(enabled[kind]==!car_setup_values(database,car,static_cast<CarSetupKind>(kind)).empty(),"Missing part availability");}
    check(stages==7,"Missing suspension-stage coverage");
    std::cout<<"PASS: "<<opens<<" enabled setup routes across 512 availability masks, original cursor wrap/clamp, disabled sounds, back/parts transitions and suspension-stage restrictions\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
