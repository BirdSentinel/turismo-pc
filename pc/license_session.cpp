#include "license_session.hpp"
#include <stdexcept>
namespace turismo {
LicenseAttemptResult run_license_attempt(Platform& platform,const std::filesystem::path& data,SimulationState& game,unsigned group,unsigned test,const LicenseAttemptOptions& options){
    if(!game.day())throw std::logic_error("License requires initialized Simulation state");
    const auto& supplied=options.race;
    if(supplied.garage_settings || supplied.championship || supplied.replay || supplied.ghost || supplied.practice_timing || supplied.arcade_completed || supplied.time_attack_completed || supplied.simulation_completed || supplied.championship_completed)
        throw std::invalid_argument("Incompatible license attempt options");
    SystemData system(data);CarDatabase db(data);
    const auto exam=license_definition(system,db,group,test);
    const auto request=resolve_license_race(system,db,group,test,options.transmission);
    auto race=supplied;race.license=LicenseRace{group,test,game.license_records().targets(exam)};
    LicenseAttemptResult result{RaceAction::Back,{},{}};
    race.license_completed=[&](const LicenseRaceResult& completed){
        if(result.race)throw std::logic_error("Duplicate license attempt result");
        result.race=completed;
    };
    // US original increments immediately before run_race_loop, including aborts.
    game.advance_day();
    result.action=run_race(platform,data,request,race);
    if(result.race){
        result.award=game.award_license_result(system,db,group,test,result.race->outcome,result.race->time_ms,options.paint_seed.value_or(static_cast<std::uint32_t>(SDL_GetTicks())));
        if(supplied.license_completed)supplied.license_completed(*result.race);
    }
    return result;
}
}
