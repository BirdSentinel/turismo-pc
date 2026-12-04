#pragma once
#include "battle_runner.hpp"
namespace turismo {
Bytes pack_battle_replay_file(const BattleReplay&,const SystemData&);
BattleReplay unpack_battle_replay_file(std::span<const std::uint8_t>,const SystemData&);
void write_battle_replay_file(const std::filesystem::path&,const BattleReplay&,const SystemData&,bool replace=true);
BattleReplay read_battle_replay_file(const std::filesystem::path&,const SystemData&);
}
