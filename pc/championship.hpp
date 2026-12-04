#pragma once
#include "system_data.hpp"
#include "car_database.hpp"
#include "opponents.hpp"
#include <array>
namespace turismo {
struct ChampionshipRound {unsigned course_id,qualifying_time_ms;};
struct ChampionshipDefinition {
    std::vector<ChampionshipRound> rounds;
    std::vector<std::string> opponents,prize_cars;
    std::array<unsigned,9> purse;
    unsigned laps;
};
// Original series indices 0..21, including spot races and endurance events.
ChampionshipDefinition championship_definition(const SystemData&,unsigned series);
unsigned championship_opponent_group(unsigned series);
unsigned championship_parameter_index(unsigned series,unsigned round);
std::array<CarSettings,5> championship_opponent_settings(const SystemData&,const CarDatabase&,unsigned series,const std::array<OpponentEntry,5>&);
enum class ChampionshipPhase {Pit,Qualifying,Final};
struct ChampionshipStage {unsigned course_id,cars,laps;bool pit,single_race;};
ChampionshipStage championship_stage(const ChampionshipDefinition&,unsigned round,ChampionshipPhase);
struct ChampionshipQualifying {
    std::array<unsigned,6> times;
    std::array<unsigned,6> order;
    unsigned player_rank;
};
ChampionshipQualifying championship_qualifying(unsigned target_ms,unsigned player_ms,std::uint32_t seed);
struct ChampionshipStandings {
    std::array<std::uint16_t,6> points; // Indexed by current car slot; player is slot zero.
    std::array<unsigned,6> order;
    unsigned player_rank;
};
ChampionshipStandings championship_standings(const std::array<std::uint16_t,6>& points,const std::array<unsigned,6>& finish_order);
// New slot -> previous slot, preserving player slot zero and the other cars' order.
std::array<unsigned,6> championship_grid_slots(const std::array<unsigned,6>& order);
}
