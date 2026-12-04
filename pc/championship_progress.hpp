#pragma once
#include "race.hpp"
namespace turismo {
enum class ChampionshipStep {QualifyingPit,Qualifying,FinalPit,Final,PostRace,Complete,Exited};
// Original championship_session flow. Points and entrant identities follow
// every grid permutation; accepting results is separate from awarding money.
class ChampionshipProgress {
public:
    ChampionshipProgress(const SystemData&,unsigned series);
    ChampionshipStep step()const{return step_;}
    unsigned round()const{return round_;}
    const ChampionshipDefinition& definition()const{return definition_;}
    const std::array<std::uint16_t,6>& points()const{return points_;}
    const std::array<unsigned,6>& entrants()const{return entrants_;}
    const ChampionshipStandings& standings()const{return standings_;}
    ChampionshipRace race()const;
    void start_qualifying();
    void skip_qualifying();
    void finish_qualifying(const ChampionshipRaceResult&);
    void start_final();
    void finish_final(const ChampionshipRaceResult&);
    void advance();
    void exit();
private:
    void require(ChampionshipStep)const;
    void final_grid(const std::array<unsigned,6>&,unsigned player_rank);
    ChampionshipDefinition definition_;unsigned series_,round_=0,player_grid_=0;
    ChampionshipStep step_=ChampionshipStep::QualifyingPit;
    std::array<unsigned,6> entrants_{0,1,2,3,4,5},last_order_{0,1,2,3,4,5};
    std::array<std::uint16_t,6> points_{};
    ChampionshipStandings standings_{};
};
}
