#pragma once
#include "formats.hpp"
namespace turismo {
// Original US BOOT state +0x40, with separate 16-byte race/replay shuffle bags.
unsigned next_race_song(std::span<std::uint8_t> state,bool replay,std::uint32_t timer_seed);
}
