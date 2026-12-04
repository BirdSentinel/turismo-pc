#include "race_standings.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
signed char g_gtmain_cars_by_rank[6]{};
void race_standings_init(CarSlot*,int);
void race_standings_update(CarSlot*,int);
}
namespace turismo {
RaceStandings::RaceStandings(std::span<CarSlot> cars):count_(static_cast<unsigned>(cars.size())){
    if(cars.empty() || cars.size()>6)throw std::invalid_argument("Invalid standings car count");
    race_standings_init(cars.data(),count_);
    std::copy_n(g_gtmain_cars_by_rank,6,order_.begin());update(cars);
}
void RaceStandings::update(std::span<CarSlot> cars){
    if(cars.size()!=count_)throw std::invalid_argument("Standings car count changed");
    std::copy(order_.begin(),order_.end(),g_gtmain_cars_by_rank);
    race_standings_update(cars.data(),count_);
    std::copy_n(g_gtmain_cars_by_rank,6,order_.begin());
}
}
