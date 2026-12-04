#pragma once
#include "race.hpp"
namespace turismo {
// Native PC replay envelope: versions 1/2 Arcade, 3 garage, 4 license, 5 championship, 6 speed test, 7 practice countdown.
// The input payload uses the original PS1 run format.
// Explicit little-endian fields avoid compiler layouts and native pointers.
Bytes pack_replay_file(const RaceReplay&,const SystemData&);
RaceReplay unpack_replay_file(std::span<const std::uint8_t>,const SystemData&);
void write_replay_file(const std::filesystem::path&,const RaceReplay&,const SystemData&,bool replace=true);
RaceReplay read_replay_file(const std::filesystem::path&,const SystemData&);
}
