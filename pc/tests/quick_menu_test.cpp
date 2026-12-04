#include "quick_menu.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    for(unsigned mode:{0u,1u,6u})for(bool replay:{false,true}){
        QuickMenu menu(mode,replay,0);
        check(menu.state().kind==(mode==0?3:mode==1?4:8),"Original quick menu kind");
        auto step=menu.update(0x4000);
        check(step.action==(replay?QuickAction::Replay:QuickAction::None),"Replay availability");
        check(step.sounds==std::vector<unsigned>{replay?4u:6u},"Replay confirmation/error sound");
        menu.update(0x40);step=menu.update(0x4000);
        check(step.action==QuickAction::Retry && step.sounds==std::vector<unsigned>{4},"Retry command");
        QuickMenu exit(mode,replay,0);exit.update(0,0x10);
        check(exit.state().menu->selected==exit.state().menu->count-1,"Repeated Up wraps to Exit");
        check(exit.update(0x4000).action==QuickAction::Exit,"Exit row");
        QuickMenu cancel(mode,replay,0);check(cancel.update(0x1000).action==QuickAction::Exit,"Triangle cancellation");
        QuickMenu records(mode,replay,0);records.update(0x40);records.update(0x40);
        if(mode==1){check(records.ghost_visible(),"Initial ghost state");
            check(records.update(0x4000).action==QuickAction::None && !records.ghost_visible(),"Original ghost toggle");
            records.update(0x40);}
        check(records.update(0x4000).action==(mode==0?QuickAction::Grid:QuickAction::Rankings),"Grid/ranking command");
        records.update(0x40);step=records.update(0x4000);
        check(step.action==(replay?QuickAction::SaveReplay:QuickAction::None),"Save replay availability/command");
        if(mode==1){records.update(0x40);check(records.update(0x4000).action==QuickAction::LoadGhost,"Load ghost command");}
        for(unsigned i=0;i<500;++i)cancel.update();
        check(cancel.state().car_yaw>=0 && cancel.state().car_yaw<4096 && cancel.state().show_car==1,"Original preview rotation/show flag");
    }
    for(bool replay:{false,true}){QuickMenu battle(2,replay,0);
        check(battle.state().kind==5 && battle.state().menu->count==4,"Original battle menu layout");
        check(battle.update(0x4000).action==(replay?QuickAction::Replay:QuickAction::None),"Battle replay availability");
        battle.update(0x40);check(battle.update(0x4000).action==QuickAction::Retry,"Battle retry");
        battle.update(0x40);check(battle.update(0x4000).action==(replay?QuickAction::SaveReplay:QuickAction::None),"Battle save replay availability");
        battle.update(0x40);check(battle.update(0x4000).action==QuickAction::Exit,"Battle exit");}
    QuickMenu first(0,false,2),second(1,true,3);first.update(0x40);second.update(0x10);
    for(bool next:{false,true})for(bool replay:{false,true})for(bool save:{false,true})for(unsigned course=0;course<21;++course){
        QuickMenu champ(3,replay,course,true,save,false,{true,false,false,next});
        check(champ.state().kind==6 && champ.state().has_next_session==next && champ.state().menu->count==3,"Original championship menu layout");
        auto cancel=champ.update(0x1000);check(cancel.action==QuickAction::None && cancel.sounds==std::vector<unsigned>{6},"Championship cancellation escaped result flow");
        for(unsigned row=0;row<3;++row){auto expected=row==0?(replay?QuickAction::Replay:QuickAction::None):row==(next?1:2)?(next?QuickAction::NextRound:QuickAction::FinishSeries):(replay && save?QuickAction::SaveReplay:QuickAction::None);
            check(champ.update(0x4000).action==expected,"Original championship row routing/gating");champ.update(0x40);}
    }
    for(unsigned course=0;course<21;++course){
        QuickMenu trial(1,true,course,true,true,false,{true});
        check(trial.state().kind==7 && trial.state().course==course,"Original Simulation kind/course");
        for(unsigned row=0;row<3;++row)trial.update(0x40);
        check(trial.update(0x4000).action==QuickAction::TimeRecords,"Simulation opened Arcade rankings");
        QuickMenu start_trial(1,false,course,false,false,true,{true,false,false});
        check(start_trial.update(0x4000).action==QuickAction::Retry,"Simulation Start");
        start_trial.update(0x40);check(start_trial.update(0x4000).action==QuickAction::None,"Unconnected ghost loading enabled");
        QuickMenu unavailable(1,false,course,false,false,false,{true,false,false});
        for(unsigned row=0;row<7;++row){auto step=unavailable.update(0x4000);
            check(step.action==(row==1?QuickAction::Retry:row==6?QuickAction::Exit:QuickAction::None),"Unconnected Simulation command enabled");unavailable.update(0x40);}
    }
    for(unsigned kind=0;kind<3;++kind)for(bool replay:{false,true})for(bool save:{false,true})for(bool records:{false,true}){
        QuickMenu speed(5,replay,kind,true,save,false,{true,false,records});
        check(speed.state().kind==kind && speed.state().menu->count==5,"Original speed menu kind/layout");
        const QuickAction expected[]={replay?QuickAction::Replay:QuickAction::None,QuickAction::Retry,records?QuickAction::SpeedRecords:QuickAction::None,replay && save?QuickAction::SaveReplay:QuickAction::None,QuickAction::Exit};
        for(auto action:expected){check(speed.update(0x4000).action==action,"Speed menu row routing/gating");speed.update(0x40);}
        check(speed.update(0x1000).action==QuickAction::Exit,"Speed menu cancel");
    }
    bool invalid=false;try{QuickMenu bad(5,true,3);}catch(const std::invalid_argument&){invalid=true;}check(invalid,"Invalid speed kind accepted");
    QuickMenu start(1,false,0,true,true,true);
    check(start.state().menu->count==3 && start.before_race(),"Time Attack pre-race layout");
    check(start.update(0x4000).action==QuickAction::Retry,"Start command");
    start.update(0x40);check(start.update(0x4000).action==QuickAction::LoadGhost,"Pre-race ghost load");
    start.update(0x40);check(start.update(0x4000).action==QuickAction::Exit,"Pre-race exit");
    QuickMenu memory_only(0,true,0,true,false);
    check(memory_only.update(0x4000).action==QuickAction::Replay,"In-memory replay disabled");
    memory_only.update(0x40);memory_only.update(0x40);memory_only.update(0x40);
    check(memory_only.update(0x4000).action==QuickAction::None,"Unavailable replay persistence enabled");
    check(first.state().menu->selected==1 && second.state().menu->selected==6,"Menu instances share selection");
    std::cout<<"PASS: original Single Race/Time Attack/Hi-Fi quick menu commands, replay gating, retry/exit, records, ghost toggle/load, repeat wrap and isolated state\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
