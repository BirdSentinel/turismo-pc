#pragma once
#include "car_database.hpp"
#include "system_data.hpp"
namespace turismo {
struct SimulationCarOffer {unsigned base_id,color,price_cents;bool not_for_sale;};
class SimulationDealer {
public:
    SimulationDealer(const std::filesystem::path&,const CarDatabase&,const SystemData&);
    std::vector<SimulationCarOffer> cars(char maker,unsigned list_type,unsigned day)const;
    CarSettings settings(const SimulationCarOffer&)const;
    unsigned purchase_template(const SimulationCarOffer&)const;
private:
    Bytes used_;const CarDatabase& database_;const SystemData& system_;
};
}
