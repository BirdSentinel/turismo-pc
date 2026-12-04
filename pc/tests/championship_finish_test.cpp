#include "championship_finish.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    unsigned cases=0;
    for(unsigned rate:{30u,60u})for(bool qualifying:{false,true})for(bool single:{false,true})for(bool skip:{false,true}){
        ChampionshipFinishSequence sequence(rate,qualifying,single);unsigned stopped=0,snapshot=0,awarded=0,frames=0;
        while(!sequence.prompt() && frames<2000){auto previous_phase=sequence.phase();auto previous_timer=sequence.timer();
            auto step=sequence.update(skip?0x4000:0);++frames;stopped+=step.stop_recording;snapshot+=step.snapshot;awarded+=step.award_points;
            check(step.action==ChampionshipFinishAction::None,"Finish accepted choice before prompt");
            if(previous_phase==6 || previous_phase==9)check(sequence.timer()==previous_timer-1,"Finish countdown changed");
            if(previous_phase>=10 && previous_phase<=12 && skip && previous_timer<48)check(sequence.phase()==previous_phase,"Confirm bypassed row reveal");
            check(sequence.rows()<=6,"Row reveal overflow");
        }
        const bool points=!qualifying && !single;
        check(sequence.prompt() && !sequence.mirror_enabled() && stopped==1 && snapshot==unsigned(points) && awarded==unsigned(points),"Finish stage signals mismatch");
        check(frames==rate*8+(points?(skip?147:rate*15):48),"Original finish timing changed");
        check(sequence.page()==(points?ChampionshipFinishPage::Totals:ChampionshipFinishPage::Race),"Wrong final page");
        auto cancel=sequence.update(0x1000);check(cancel.action==ChampionshipFinishAction::None && sequence.selection()==0,"Cancel escaped finish");
        auto right=sequence.update(0x20);check(sequence.selection()==1 && right.sounds==std::vector<unsigned>{0},"Footer right/sound");
        auto left=sequence.update(0x80);check(sequence.selection()==0 && left.sounds==std::vector<unsigned>{0},"Footer left/sound");
        auto end=sequence.update(skip?0x4020:0x4000);check(end.action==(skip?ChampionshipFinishAction::Next:ChampionshipFinishAction::Replay),"Footer replay/next routing");
        auto again=sequence.update(0x4000);check(again.action==end.action && !again.stop_recording && !again.award_points && again.sounds.empty(),"Duplicate finish side effects");++cases;
    }
    ChampionshipFinishSequence replay(30,true,false,true);for(unsigned i=1;i<240;++i)check(replay.update().action==ChampionshipFinishAction::None,"Replay ended early");
    check(replay.update().action==ChampionshipFinishAction::ReplayEnded,"Original replay end route");
    ChampionshipFinishSequence a(30,true,false),b(60,false,false);a.update();b.update();b.update();check(a.timer()==239 && b.timer()==478,"Finish instances share state");
    bool rejected=false;try{ChampionshipFinishSequence invalid(50,false,false);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid rate accepted");
    std::cout<<"PASS: "<<cases<<" original championship finish flows, row gates, automatic/manual pages, once-only points/recording signals, footer choices and replay end\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
