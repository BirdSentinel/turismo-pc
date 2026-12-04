#include "license_result.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");unsigned cases=0;
    for(int medal=1;medal<=3;++medal)for(int slot:{-1,0,7})for(unsigned flags=0;flags<8;++flags){
        LicenseResultMenu menu(argv[1],medal,slot,(cases/8)%3,cases%8,flags);
        check(menu.state().timer==0 && menu.state().medal==medal && menu.state().slot==slot && menu.state().flags==flags && menu.state().title && *menu.state().title && menu.music_track()==19,"Original result initialization");
        check(menu.state().pose.rotation[2]==0 && menu.state().pose.remaining==120,"License pose differs from original initialization");
        auto idle=menu.update(0x4000,false);check(idle.destination==LicenseResultDestination::None && idle.sounds.empty() && menu.state().timer==0,"Inactive result advanced timer");
        for(unsigned frame=1;frame<=90;++frame){auto step=menu.update(0x4000);
            check(step.destination==LicenseResultDestination::None && menu.state().timer==frame,"Early confirmation or wrong result timer");
            check(step.sounds==(frame==31?std::vector<unsigned>{1}:std::vector<unsigned>{}),"Result reveal sound timing");
            if(frame==31)check(menu.state().title_countdown==8,"Title slide not started");
        }
        auto direction=menu.update(0x20);check(direction.destination==LicenseResultDestination::None && menu.state().timer==90,"D-pad dismissed result");
        auto step=menu.update(0x4000);auto expected=slot>=0?LicenseResultDestination::NameEntry:flags&1?LicenseResultDestination::LicenseAward:flags&4?LicenseResultDestination::CarAward:LicenseResultDestination::Session;
        check(step.destination==expected && step.sounds==std::vector<unsigned>{4},"Result routing priority");
        auto pose=menu.state().pose;auto repeat=menu.update(0x4000);check(repeat.destination==expected && repeat.sounds.empty() && menu.state().pose.position[2]==pose.position[2],"Terminal result repeated side effects");++cases;
    }
    for(int medal:{-1,0}){LicenseResultMenu skipped(argv[1],medal,-1,0,0,0);check(skipped.update().destination==LicenseResultDestination::Session && skipped.music_track()==0,"Failed/aborted US result must bypass medal screen");++cases;}
    for(unsigned group=0;group<3;++group)for(unsigned flags:{1u,3u,5u,7u}){
        LicenseResultMenu acquired(argv[1],3,-1,group,7,flags);acquired.begin_license_award();
        check(acquired.acquired() && acquired.music_track()==15 && acquired.state().award_timer==0 && acquired.state().pose.rotation[0]==champion_initial_pose().rotation[0]+1024,"License acquisition init/music/quarter turn");
        acquired.update(0x4000,false);check(acquired.state().award_timer==0,"Inactive acquisition timer");
        for(unsigned f=1;f<=120;++f){auto step=acquired.update(f<90?0x4000:0);check(step.destination==LicenseResultDestination::None && acquired.state().award_timer==std::min(f,90u),"Acquisition gate/timer");check(step.sounds==(f==31?std::vector<unsigned>{1}:std::vector<unsigned>{}),"Acquisition reveal sound");}
        auto settled=acquired.state().pose;acquired.update(0x20);check(std::equal(std::begin(settled.rotation),std::end(settled.rotation),std::begin(acquired.state().pose.rotation)),"License card kept spinning after entrance");
        auto step=acquired.update(0x4000);check(step.destination==(flags&4?LicenseResultDestination::CarAward:LicenseResultDestination::Session) && step.sounds==std::vector<unsigned>{4},"License acquisition car/session routing");
        check(acquired.update(0x4000).sounds.empty(),"Acquisition terminal repeated sound");++cases;
    }
    LicenseResultMenu first(argv[1],1,-1,0,0,0),second(argv[1],3,0,2,7,5);first.update();check(second.state().timer==0 && first.state().timer==1,"Result instances share state");
    bool rejected=false;try{LicenseResultMenu bad(argv[1],4,0,0,0,0);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid medal accepted");
    std::cout<<"PASS: "<<cases<<" original license result routes, 90-frame gate, title/sound timing, medal initialization, terminal/instance isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
