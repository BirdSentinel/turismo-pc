#pragma once
#include "race.hpp"
#include "simulation_state.hpp"
namespace turismo {
struct LicenseAttemptOptions {
    RaceOptions race;
    unsigned transmission=0;
    std::optional<std::uint32_t> paint_seed;
};
struct LicenseAttemptResult {
    RaceAction action;
    std::optional<LicenseRaceResult> race;
    std::optional<LicensePrizeAward> award;
};
// One original run_gt_mode_session attempt: advances the day even on abort.
// Result/name/retry UI and explicit Save belong to the enclosing session.
LicenseAttemptResult run_license_attempt(Platform&,const std::filesystem::path&,SimulationState&,unsigned group,unsigned test,const LicenseAttemptOptions& = {});
}
