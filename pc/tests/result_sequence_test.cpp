#include "result_sequence.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    ResultSequence two_laps(0,3,0,2);unsigned cues=0;
    for(unsigned frame=1;frame<=140;++frame){
        auto step=two_laps.update(0x4000);for(auto sound:step.sounds){check(sound==1,"Unexpected reveal sound");++cues;}
        check(step.destination==ResultDestination::None,"Result reveal accepted confirmation early");
        const auto& state=two_laps.state();
        if(frame==67)check(state.rank_slide==6,"Rank reveal timing");
        if(frame==91)check(state.total_slide==5,"Total reveal/animation timing");
        if(frame==115)check(state.laps_shown==1 && state.lap_slide==5,"First lap reveal");
        if(frame==128)check(state.laps_shown==2 && state.lap_slide==5,"Second lap reveal");
    }
    check(two_laps.state().timer==127 && cues==7,"Two-lap reveal completion/cue count");
    auto done=two_laps.update(0x4000);check(done.destination==ResultDestination::NameEntry && done.sounds==std::vector<unsigned>{4},"Record name-entry transition");
    check(two_laps.update(0x4000).sounds.empty(),"Finished sequence repeats confirmation");
    unsigned cases=0;
    for(unsigned mode:{0u,1u,5u,6u,7u})for(unsigned mask=0;mask<4;++mask)for(int rank:{-1,0,5})for(unsigned laps:{1u,2u,4u,100u}){
        ResultSequence sequence(mode,mask,rank,laps);unsigned frames=0;
        check(sequence.music_track()==(mask?18u:16u),"Original record-based result song");
        while(sequence.state().timer!=127 && frames<2000){sequence.update();++frames;}
        check(frames<2000 && sequence.state().laps_shown==laps,"Result reveal did not finish all laps");
        check(sequence.state().car_yaw>=0 && sequence.state().car_yaw<4096,"Car preview yaw wrap");
        if(laps>=4){sequence.update(0x800);check(sequence.state().scroll.selected<=int(laps)-2,"Page down overran lap window");
            sequence.update(0x400);check(sequence.state().scroll.selected>=1,"Page up overran lap window");}
        auto destination=sequence.update(0x8).destination;
        bool name=mode!=5 && (mask || ((mode==1 || mode==6) && rank>=0));
        check(destination==(name?ResultDestination::NameEntry:ResultDestination::Exit),"Original result destination rule");++cases;
    }
    for(unsigned winner=0;winner<3;++winner){ResultSequence battle(2,winner,-1,1);unsigned cues=0;
        check(battle.music_track()==18,"Battle result original song");
        for(unsigned f=1;f<=118;++f){auto step=battle.update(0x4000);check(step.destination==ResultDestination::None,"Battle accepted early confirmation");cues+=step.sounds.size();
            if(f==113)check(battle.state().total_slide==5,"Battle total reveal timing");}
        check(battle.state().timer==118 && cues==2,"Battle reveal cadence");
        check(battle.update(0x4000).destination==ResultDestination::Exit,"Battle result entered record-name screen");}
    ResultSequence first(0,0,4,2),second(6,1,7,1);
    for(unsigned mode:{3u,4u})for(int rank=-1;rank<20;++rank){
        ResultSequence speed(mode,0,rank,1);
        check(speed.music_track()==(rank<0?16u:18u),"Original speed-test rank-based music");
    }
    first.update();second.update();second.update();check(first.state().timer==1 && second.state().timer==2,"Result instances share mutable state");
    std::cout<<"PASS: original reveal cadence, sounds, two-lap sequence, "<<cases<<" result/name-entry transitions, 100-lap scrolling and isolated state\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
