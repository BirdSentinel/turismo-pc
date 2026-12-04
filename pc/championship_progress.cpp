#include "championship_progress.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
namespace {
std::array<unsigned,6> result_order(const ChampionshipRaceResult& result,unsigned series,unsigned round){
    if(result.series!=series || result.round!=round || result.rank>=6 || !result.total_ms)throw std::invalid_argument("Mismatched championship result");
    std::array<unsigned,6> order{};for(unsigned i=0;i<6;++i)order[i]=static_cast<unsigned char>(result.finish_order[i]);
    championship_grid_slots(order); // Validate the permutation before any mutation.
    if(order[result.rank]!=0)throw std::invalid_argument("Championship player rank disagrees with finish order");return order;
}
}
ChampionshipProgress::ChampionshipProgress(const SystemData& system,unsigned series):definition_(championship_definition(system,series)),series_(series){}
void ChampionshipProgress::require(ChampionshipStep step)const{if(step_!=step)throw std::logic_error("Invalid championship transition");}
ChampionshipRace ChampionshipProgress::race()const{
    if(step_==ChampionshipStep::Complete || step_==ChampionshipStep::Exited)throw std::logic_error("Championship has ended");
    auto phase=step_==ChampionshipStep::Qualifying?ChampionshipPhase::Qualifying:step_==ChampionshipStep::Final || step_==ChampionshipStep::PostRace?ChampionshipPhase::Final:ChampionshipPhase::Pit;
    return {series_,round_,phase,player_grid_,entrants_};
}
void ChampionshipProgress::start_qualifying(){require(ChampionshipStep::QualifyingPit);step_=ChampionshipStep::Qualifying;}
void ChampionshipProgress::final_grid(const std::array<unsigned,6>& order,unsigned rank){
    auto slots=championship_grid_slots(order);auto previous_entrants=entrants_;auto previous_points=points_;
    for(unsigned i=0;i<6;++i){entrants_[i]=previous_entrants[slots[i]];points_[i]=previous_points[slots[i]];}
    player_grid_=rank;step_=ChampionshipStep::FinalPit;
}
void ChampionshipProgress::skip_qualifying(){
    if(step_!=ChampionshipStep::QualifyingPit && step_!=ChampionshipStep::Qualifying)throw std::logic_error("Qualifying cannot be skipped here");
    final_grid(last_order_,5);
}
void ChampionshipProgress::finish_qualifying(const ChampionshipRaceResult& result){
    require(ChampionshipStep::Qualifying);auto order=result_order(result,series_,round_);
    if(!result.qualifying || result.qualifying->order!=order || result.qualifying->player_rank!=result.rank || result.qualifying->times[0]!=result.total_ms)
        throw std::invalid_argument("Missing or inconsistent qualifying classification");
    final_grid(order,result.rank);
}
void ChampionshipProgress::start_final(){require(ChampionshipStep::FinalPit);step_=ChampionshipStep::Final;}
void ChampionshipProgress::finish_final(const ChampionshipRaceResult& result){
    require(ChampionshipStep::Final);auto order=result_order(result,series_,round_);
    if(result.qualifying)throw std::invalid_argument("Qualifying result submitted as final");
    auto standings=championship_standings(points_,order);standings_=standings;points_=standings.points;last_order_=order;step_=ChampionshipStep::PostRace;
}
void ChampionshipProgress::advance(){require(ChampionshipStep::PostRace);++round_;player_grid_=0;
    step_=round_==definition_.rounds.size()?ChampionshipStep::Complete:ChampionshipStep::QualifyingPit;
}
void ChampionshipProgress::exit(){
    if(step_==ChampionshipStep::Complete || step_==ChampionshipStep::Exited)throw std::logic_error("Championship already ended");step_=ChampionshipStep::Exited;
}
}
