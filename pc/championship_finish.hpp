#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>
namespace turismo {
enum class ChampionshipFinishPage {Finish,Race,Points,Totals};
enum class ChampionshipFinishAction {None,Next,Replay,ReplayEnded};
struct ChampionshipFinishStep {
    bool stop_recording=false,snapshot=false,award_points=false;
    ChampionshipFinishAction action=ChampionshipFinishAction::None;
    std::vector<unsigned> sounds;
};
// Original finish/update and footer input, with instance-owned native state.
class ChampionshipFinishSequence {
public:
    ChampionshipFinishSequence(unsigned rate,bool qualifying,bool single_race,bool replay=false);
    // Phase 11 entry once the race page is done (RaceFinish runs phases 6..9).
    // The footer starts on REPLAY: race_timing_reset's choice_box_reset is the
    // only writer before phase 13 in a championship final.
    static ChampionshipFinishSequence after_race_result(unsigned rate);
    ChampionshipFinishStep update(std::uint16_t pressed=0);
    ChampionshipFinishPage page()const;
    unsigned rows()const{return page()==ChampionshipFinishPage::Finish?0:std::min(6u,unsigned(timer_)>>3);}
    bool prompt()const{return (phase_==8 || phase_==13) && rows()==6;}
    unsigned selection()const{return selection_;}
    unsigned blink()const{return static_cast<unsigned short>(blink_);}
    unsigned phase()const{return phase_;}
    unsigned timer()const{return timer_;}
    bool mirror_enabled()const{return mirror_;}
private:
    unsigned rate_;bool replay_;
    short phase_,timer_,selection_=0,blink_=0;
    unsigned char exit_=0;char mirror_=1;
};
}
