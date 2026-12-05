#include "race_pause.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    RacePause pause;PadState input;
    input.buttons=Start;check(pause.update(input)==std::vector<unsigned>{2} && pause.active(),"Start pause cue/state");
    check(pause.update(input).empty() && pause.active(),"Held Start toggles pause");
    input.buttons=0;pause.update(input);input.buttons=Up;
    check(pause.update(input)==std::vector<unsigned>{0} && pause.selected()==1,"Up wrap");
    for(unsigned frame=2;frame<15;++frame)check(pause.update(input).empty(),"Repeat fired before delay");
    check(pause.update(input)==std::vector<unsigned>{0} && pause.selected()==0,"Original 15-frame repeat");
    for(unsigned frame=0;frame<4;++frame)check(pause.update(input).empty(),"Repeat fired before interval");
    check(pause.update(input)==std::vector<unsigned>{0} && pause.selected()==1,"Original five-frame repeat");
    input.buttons=0;pause.update(input);input.buttons=Down;pause.update(input);check(pause.selected()==0,"Down wrap");
    input.buttons=0;pause.update(input);input.buttons=Cross;
    check(pause.update(input)==std::vector<unsigned>{2} && !pause.active(),"Continue confirmation");
    input.buttons=0;pause.update(input);input.buttons=Start;pause.update(input);input.buttons=0;pause.update(input);
    input.left_y=255;pause.update(input);check(pause.selected()==1,"Analog menu navigation");
    input.left_y=128;pause.update(input);input.buttons=Circle;
    check(pause.update(input)==std::vector<unsigned>{4} && pause.exiting(),"Exit confirmation");
    {   // PC Options row: inserted before Exit, confirm keeps the pause open.
        RacePause menu;menu.set_options_menu(true);PadState pad{};pad.buttons=Start;menu.update(pad);
        pad.buttons=Down;menu.update(pad);check(menu.selected()==1,"Options row position");
        pad.buttons=Cross;check(menu.update(pad)==std::vector<unsigned>{4} && menu.opening_options() && menu.active() && !menu.exiting(),"Options confirmation");
        pad.buttons=0;menu.update(pad);check(!menu.opening_options(),"Options request lasts one tick");
        pad.buttons=Up;menu.update(pad);pad.buttons=0;menu.update(pad);pad.buttons=Up;menu.update(pad);check(menu.selected()==2,"Exit moved below Options");
        pad.buttons=Circle;menu.update(pad);check(menu.exiting() && !menu.opening_options(),"Exit after Options row");
        RacePause ghost(true);ghost.set_options_menu(true);pad.buttons=Start;ghost.update(pad);pad.buttons=Up;ghost.update(pad);
        check(ghost.selected()==3,"Time Attack list gains Options");pad.buttons=0;ghost.update(pad);pad.buttons=Up;ghost.update(pad);
        pad.buttons=Cross;ghost.update(pad);check(ghost.opening_options(),"Time Attack Options row");
    }
    RacePause qualifying(false,true,true);input={};input.buttons=Start;qualifying.update(input);
    input.buttons=Down;qualifying.update(input);check(qualifying.selected()==1 && qualifying.qualifying_menu(),"Missing qualifying skip row");
    input.buttons=Cross;check(qualifying.update(input)==std::vector<unsigned>{4} && qualifying.skipping_qualifying() && !qualifying.exiting(),"Skip qualifying must differ from event exit");
    check(!qualifying.pause_for_disconnect(),"Disconnect cancelled skip");
    RacePause qualifying_exit(false,true,true);input.buttons=Start;qualifying_exit.update(input);input.buttons=Up;qualifying_exit.update(input);
    check(qualifying_exit.selected()==2,"Qualifying exit row wrap");input.buttons=Circle;qualifying_exit.update(input);
    check(qualifying_exit.exiting() && !qualifying_exit.skipping_qualifying(),"Qualifying exit became skip");
    for(auto mode:{PracticePauseMode::BeforeQualifying,PracticePauseMode::BeforeFinal}){
        unsigned rows=mode==PracticePauseMode::BeforeQualifying?5:4;
        for(unsigned row=0;row<rows;++row){RacePause practice(false,true,false,mode);input={};input.buttons=Start;practice.update(input);
            for(unsigned i=0;i<row;++i){input.buttons=0;practice.update(input);input.buttons=Down;practice.update(input);}
            check(practice.selected()==row && practice.practice_menu()==mode,"Practice menu row selection");
            input.buttons=Cross;auto cue=practice.update(input);check(cue==std::vector<unsigned>{row?4u:2u},"Practice command sound");
            check(practice.returning_to_pit()==(row==1) && practice.starting_stage()==(row==2),"Practice pit/start commands");
            check(practice.skipping_qualifying()==(rows==5 && row==3) && practice.exiting()==(row==rows-1),"Practice skip/exit commands");
            if(row==0)check(!practice.active(),"Practice Continue did not resume");
        }
    }
    RacePause disabled;input.buttons=Start;check(disabled.update(input,false).empty() && !disabled.active(),"Finish accepts pause");
    check(disabled.update(input).empty() && !disabled.active(),"Disabled update lost button history");
    RacePause ghost(true,false);input={};input.buttons=Select;
    check(ghost.update(input).empty() && ghost.ghost_visible() && !ghost.active(),"Select ghost toggle without pause");
    ghost.update(input);check(ghost.ghost_visible(),"Held Select toggled ghost twice");
    input.buttons=Start;ghost.update(input);input.buttons=Down;ghost.update(input);
    check(ghost.selected()==1 && ghost.active(),"Time Attack ghost row");
    input.buttons=Cross;check(ghost.update(input)==std::vector<unsigned>{4} && !ghost.ghost_visible() && ghost.active(),"Ghost row confirmation");
    input.buttons=Down;ghost.update(input);check(ghost.selected()==2,"Time Attack exit row");
    input.buttons=Circle;check(ghost.update(input)==std::vector<unsigned>{4} && ghost.exiting(),"Time Attack exit confirmation");
    RacePause other(true);input.buttons=Select;other.update(input);
    check(!other.ghost_visible() && !ghost.ghost_visible(),"Ghost state instance isolation");
    RacePause battle;std::array<PadState,2> pads{};
    pads[0].buttons=Start;battle.update_two(pads);check(battle.active(),"P1 battle pause");
    pads[1].buttons=Start;battle.update_two(pads);check(!battle.active(),"P2 Start edge lost while P1 holds Start");
    battle.update_two(pads);check(!battle.active(),"Held battle Start toggles twice");
    pads={};battle.update_two(pads);pads[1].buttons=Start;battle.update_two(pads);
    pads[1].buttons=Down;battle.update_two(pads);check(battle.active() && battle.selected()==1,"P2 pause navigation");
    pads[1].buttons=Cross;battle.update_two(pads);check(battle.exiting(),"P2 pause exit");
    RacePause single;input={};single.update(input);check(!single.active() && !single.exiting(),"Battle pad leaked into single-player menu");
    check(single.pause_for_disconnect() && single.active() && single.selected()==0,"Disconnect must select Continue");
    input.buttons=Down;single.update(input);check(single.selected()==1,"Disconnect pause navigation");
    check(!single.pause_for_disconnect() && single.active() && single.selected()==1,"Repeated disconnect changed paused menu");
    input.buttons=Cross;single.update(input);check(single.exiting() && !single.pause_for_disconnect(),"Disconnect cancelled requested exit");
    std::cout<<"PASS: original US pause update, independent two-player edges, cues, repeat, continue/exit and ghost controls\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
