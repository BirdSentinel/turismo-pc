#pragma once
#include "championship.hpp"
#include "menu.hpp"
namespace turismo {
class ChampionshipTable {
public:
    ChampionshipTable(const SystemData&,std::array<unsigned,6> car_ids,std::array<std::uint16_t,6> previous_points,std::array<unsigned,6> finish_order);
    // Original row reveal (0..6), then previous+earned or final totals.
    void draw(MenuRenderer&,unsigned rows,bool totals_only)const;
    const ChampionshipStandings& standings()const{return standings_;}
private:
    const SystemData& system_;
    std::array<unsigned,6> cars_,order_;
    std::array<std::uint16_t,6> previous_;
    ChampionshipStandings standings_;
};
}
