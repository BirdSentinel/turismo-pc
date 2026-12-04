#pragma once
#include "simulation_state.hpp"
#include <vector>
namespace turismo {
struct SimulationTradeOffer {
    CarSettings car;
    std::uint32_t original_price;
    std::uint64_t total_price;
    std::string name;
};
// An owned snapshot: browsing and buying never modifies the source save.
class SimulationTradeSource {
public:
    SimulationTradeSource(const CarDatabase&,std::span<const std::uint8_t> save);
    static SimulationTradeSource load(const CarDatabase&,const std::filesystem::path&);
    const std::vector<SimulationTradeOffer>& offers()const{return offers_;}
    CarTrade buy(SimulationState&,const CarDatabase&,unsigned index)const;
private:
    std::vector<SimulationTradeOffer> offers_;
};
}
