#include "championship.hpp"
#include "simulation_state.hpp"
#include <algorithm>
namespace turismo {
ChampionshipPrizeAward SimulationState::award_championship(const SystemData& system,const CarDatabase& db,unsigned series,unsigned rank,std::uint32_t prize_seed,std::uint32_t paint_seed){
    auto definition=championship_definition(system,series);
    // Validate and prepare all changes before committing to the live save. A
    // missing/malformed prize asset must not leave only half the reward applied.
    Bytes staged(state_.begin(),state_.end());SimulationState transaction(staged);
    ChampionshipPrizeAward award{transaction.award_championship_result(definition.purse,series,rank),{},false};
    if(award.result.winner && !definition.prize_cars.empty()){
        // The original chooses the prize directly from the timer, then takes a
        // separate timer sample and RNG step for the chosen car's paint.
        award.car=definition.prize_cars[prize_seed%definition.prize_cars.size()];
        award.car_added=transaction.grant_prize_car(system,db,award.car,paint_seed);
    }
    std::copy(staged.begin(),staged.end(),state_.begin());return award;
}
}
