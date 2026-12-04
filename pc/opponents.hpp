#pragma once
#include "system_data.hpp"
#include <array>
namespace turismo {
struct OpponentEntry {
    unsigned car_id{},color{},grid_slot{};
    bool operator==(const OpponentEntry&) const = default;
};
struct ArcadeOpponents {
    std::array<OpponentEntry,5> entries;
    unsigned car_class{},target_time_ms{};
    std::uint32_t seed{};
    bool operator==(const ArcadeOpponents&) const = default;
};
// Original six draws are preserved, including the unused sixth entry: replay
// random consumption and paint selection depend on it. The player starts sixth.
ArcadeOpponents select_arcade_opponents(const SystemData&,unsigned player_id,
    unsigned player_color,unsigned course_ranking_index,std::uint32_t seed);
// Championship sessions draw exactly five cars, unlike Arcade's six draws.
std::array<OpponentEntry,5> select_championship_opponents(const SystemData&,unsigned series,
    unsigned player_id,unsigned player_color,std::uint32_t seed);
}
