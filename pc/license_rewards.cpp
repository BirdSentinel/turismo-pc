#include "simulation_state.hpp"
#include <algorithm>
namespace turismo {
LicensePrizeAward SimulationState::award_license_result(const SystemData& system,const CarDatabase& db,unsigned group,unsigned test,int outcome,unsigned time,std::uint32_t paint_seed){
    auto exam=license_definition(system,db,group,test);Bytes staged(state_.begin(),state_.end());SimulationState transaction(staged);
    LicensePrizeAward award{transaction.license_records().store(exam,outcome,time),{},false};
    if(award.result.all_gold){constexpr const char* prizes[]={"dcphn","t-rdn","n-00n"};award.car=prizes[group];award.car_added=transaction.grant_prize_car(system,db,award.car,paint_seed);}
    std::copy(staged.begin(),staged.end(),state_.begin());return award;
}
}
