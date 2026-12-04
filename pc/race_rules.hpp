#pragma once
#include "race_standings.hpp"
namespace turismo {
struct ChampionshipRuleSelection {unsigned series,round;};
// Owns the original global tuning state for one native race.
class RaceRules {
public:
    RaceRules(unsigned difficulty,unsigned course,bool single_race=true,bool arcade=true);
    explicit RaceRules(ChampionshipRuleSelection);
    ~RaceRules();
    RaceRules(const RaceRules&)=delete;
    RaceRules& operator=(const RaceRules&)=delete;
    void update(std::span<CarSlot>,std::span<const signed char> order,int lap_length);
    void configure_battle(unsigned handicap,unsigned tire_damage);
    void update_battle(std::span<CarSlot,2>,int lap_length);
    const std::array<unsigned char,32>& parameters() const{return parameters_;}
private:
    std::array<unsigned char,32> parameters_{},previous_{};
    int previous_scale_;
    bool enabled_;
    unsigned battle_handicap_=0;
    std::array<int,8> previous_tires_{};
    std::array<unsigned char,120> previous_aids_{};
};
}
