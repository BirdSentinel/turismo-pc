#pragma once
#include "original_replay.hpp"
#include "race.hpp"
#include "battle_runner.hpp"
namespace turismo {
struct OriginalRaceReplaySetup {
    RaceReplay replay;
    std::array<OpponentEntry,5> opponents;
};
// Restores the supplied six-car Arcade/championship recordings. Battle has
// two input streams and must use its own runner, never a single-car fallback.
OriginalRaceReplaySetup resolve_original_race_replay(const SystemData&,const CarDatabase&,const OriginalReplay&);
// Original Battle headers do not contain the global handicap/tire options;
// replay_session retains these from the current game's options block.
BattleReplay resolve_original_battle_replay(const SystemData&,const CarDatabase&,const OriginalReplay&,unsigned handicap,unsigned tire_damage);
}
