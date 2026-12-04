#include "license_menu.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void select(LicenseMenu& menu,unsigned row){for(unsigned n=0;menu.scroll().selected!=row && n<6;++n)menu.update(0x40);check(menu.scroll().selected==row,"Menu row unreachable");}
int main(){try{
    unsigned cases=0;
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test)for(unsigned mask=0;mask<128;++mask)for(int medal:{-1,0,1,2,3}){
        std::array<std::uint8_t,8> ranks{};for(unsigned i=0;i<7;++i)ranks[i]=mask&(1u<<i)?1+(i%3):0;
        unsigned count=mask==127?8:7,next=std::min(test+1,count-1);
        LicenseMenu menu(group,test,medal,ranks);
        check(menu.state().count==8 && menu.state().unlocked==count && menu.state().next_test==next && menu.music_track()==22,"Original license menu initialization/unlock");
        check(menu.scroll().selected==(medal==0?1:0),"US failure selection");
        auto idle=menu.update(0x4000,0,false);check(idle.action==LicenseMenuAction::None && idle.sounds.empty(),"Inactive license menu input");
        select(menu,2);auto left=menu.update(0x80);check(left.action==LicenseMenuAction::None && menu.state().next_test==(next?next-1:count-1) && left.sounds==std::vector<unsigned>{0},"Session left wrap/sound");
        menu.update(0,0x20);check(menu.state().next_test==next,"Repeated session right");
        auto chosen=menu.update(0x4000);check(chosen.action==(next==test?LicenseMenuAction::Retry:LicenseMenuAction::ChangeTest) && chosen.test==next,"Selected session retry/change dispatch");
        for(unsigned row:{0u,1u,3u,4u,5u}){select(menu,row);auto step=menu.update(0x4000);auto expected=row==0?LicenseMenuAction::Replay:row==1?LicenseMenuAction::Retry:row==3?LicenseMenuAction::SaveReplay:row==4?LicenseMenuAction::Records:LicenseMenuAction::Exit;
            check(step.action==expected && step.sounds==std::vector<unsigned>{4},"License menu action/sound");}
        auto cancel=menu.update(0x1000);check(cancel.action==LicenseMenuAction::Exit && cancel.sounds==std::vector<unsigned>{2},"Cancel exit");
        ++cases;
    }
    std::array<std::uint8_t,8> ranks{};LicenseMenu first(0,0,1,ranks),second(2,7,0,ranks);first.update(0x40);check(first.scroll().selected==1 && second.scroll().selected==1 && second.state().next_test==6,"Menu instance isolation");
    select(first,2);for(unsigned n=0;n<7;++n)first.update(0x20);check(first.state().next_test==1,"Session wrap cycle");
    select(first,0);auto before=first.state().next_test;first.update(0x20);check(first.state().next_test==before,"Non-session row changed test");
    first.set_replay_available(false);check(first.scroll().selected==1,"Unavailable replay retained focus");
    for(unsigned row:{0u,3u}){select(first,row);auto denied=first.update(0x4000);check(denied.action==LicenseMenuAction::None && denied.sounds==std::vector<unsigned>{6},"Unavailable replay accepted");}
    first.set_replay_available(true);check(first.update(0x4000).action==LicenseMenuAction::SaveReplay,"Replay availability did not restore command");
    for(unsigned n=0;n<4;++n){bool rejected=false;try{auto bad=ranks;if(n==3)bad[2]=4;LicenseMenu invalid(n==0?3:0,n==1?8:0,n==2?4:1,bad);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid license menu input accepted");}
    std::cout<<"PASS: "<<cases<<" original license session configurations, all six commands, final-test unlock, repeated-input wrapping and instance isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
