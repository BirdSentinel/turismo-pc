#include "simulation_trade.hpp"
#include "save_game.hpp"
#include <fstream>
#include <stdexcept>
namespace turismo {
SimulationTradeSource::SimulationTradeSource(const CarDatabase& db,std::span<const std::uint8_t> save){
    Bytes state(46048);
    unpack_game_save(state,save);
    SimulationState source(state);
    // Do not call enter(): an unstarted Simulation save must remain empty.
    if(!source.day() || !source.car_count())return;
    offers_.reserve(source.car_count());
    for(unsigned i=0;i<source.car_count();++i){
        auto car=source.car(i);auto price=source.car_price(i);
        auto total=source.trade_price_cents(db,car,price);
        offers_.push_back({car,price,total,db.full_name(car)});
    }
}
SimulationTradeSource SimulationTradeSource::load(const CarDatabase& db,const std::filesystem::path& path){
    // Bound the read before allocating, including for user-selected files.
    std::ifstream file(path,std::ios::binary|std::ios::ate);
    if(!file || file.tellg()!=save_game_size)throw std::runtime_error("Cannot read a complete US game save");
    GameSave save{};file.seekg(0);file.read(reinterpret_cast<char*>(save.data()),save.size());
    if(!file)throw std::runtime_error("Trade save read failed");
    return SimulationTradeSource(db,save);
}
CarTrade SimulationTradeSource::buy(SimulationState& game,const CarDatabase& db,unsigned index)const{
    const auto& offer=offers_.at(index);
    return game.trade_car(db,offer.car,offer.original_price);
}
}
