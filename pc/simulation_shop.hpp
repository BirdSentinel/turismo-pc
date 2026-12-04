#pragma once
#include "car_database.hpp"
#include <optional>
namespace turismo {
struct SimulationPartOffer {unsigned type,id,price_cents;};
// Settings and offer IDs use the one-based on-card representation.
std::vector<SimulationPartOffer> simulation_shop_parts(const CarDatabase&,const CarSettings&,unsigned type);
unsigned simulation_part_price(const CarDatabase&,unsigned type,unsigned id);
struct SimulationShopPage {unsigned kind;std::optional<SimulationPartOffer> offer;};
std::optional<SimulationShopPage> simulation_shop_page(const CarDatabase&,const CarSettings&,std::string_view page);
CarSettings simulation_part_preview(const CarDatabase&,const CarSettings&,const SimulationPartOffer&);
}
