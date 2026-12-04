#include "original_replay.hpp"
#include "race.hpp"
#include "replay_input.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2 || argc==3,"Need data [recording name or all]");SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    OriginalReplayArchive archive(read_file(std::filesystem::path(argv[1])/"REPLAY.DAT"));unsigned checked=0,different=0;
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test){
        std::string name=std::string(group==0?"B-":group==1?"A-":"IA-")+std::to_string(test+1);auto* entry=archive.find(name);check(entry,"Missing license recording");
        auto& session=entry->session;auto expected=license_definition(system,db,group,test);
        auto request=resolve_license_race(system,db,group,test,session.cars[0][93]);
        check(request.car_id==session.player_ids[0] && request.course_id==session.course,"Original license assets mismatch");
        check(entry->mode_detail==group*16+test && session.event_kind==4 && session.car_count==1 && session.frame_rate_mode==2,"Original license event metadata");
        auto recorded=db.specification(session.cars[0]);auto runtime=load_race_car_specification(db,request).specification;
        if(recorded!=runtime){++different;std::cout<<name<<" specification differences:";for(unsigned i=0;i<recorded.size();++i)if(recorded[i]!=runtime[i])std::cout<<' '<<i<<':'<<unsigned(recorded[i])<<'/'<<unsigned(runtime[i]);std::cout<<'\n';}
        ++checked;
    }
    check(different==0,"Original license recording physics differs from current runtime setup");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;unsigned played=0,failed=0;
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test){
        std::string name=std::string(group==0?"B-":group==1?"A-":"IA-")+std::to_string(test+1);
        const std::string selected=argc==3?argv[2]:"B-1";
        if(selected!="all" && selected!=name)continue;
        auto& entry=*archive.find(name);RaceReplay replay;
        replay.request=resolve_license_race(system,db,group,test,entry.session.cars[0][93]);
        replay.license=LicenseRace{group,test};replay.input=entry.input;replay.total_ms=entry.time_ms;
        RaceOptions options;options.fast=true;options.max_frames=ReplayInput(entry.input).frames()+100;options.replay=&replay;
        unsigned rendered=0;std::optional<LicenseRaceResult> result;
        options.observe=[&](unsigned,const CarSlot&,const Image&){++rendered;};
        options.license_completed=[&](const LicenseRaceResult& value){result=value;};
        auto action=run_race(platform,argv[1],replay.request,options);++played;
        const bool matched=action==RaceAction::Back && result && result->outcome==1 && result->time_ms==entry.time_ms;
        std::cout<<(matched?"PASS ":"FAIL ")<<name<<": rendered "<<rendered<<", stored time "<<entry.time_ms;
        if(result)std::cout<<", runtime time "<<result->time_ms<<", outcome "<<result->outcome;
        else std::cout<<", no result";
        std::cout<<std::endl;if(!matched)++failed;
    }
    check(played!=0,"Unknown license recording name");
    check(failed==0,"Original license recordings do not reproduce their successful stored results");
    std::cout<<"PASS: "<<checked<<" original license configurations and "<<played<<" original playbacks\n";

}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
