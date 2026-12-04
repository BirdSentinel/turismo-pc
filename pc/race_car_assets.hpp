#pragma once
#include "car_assets.hpp"
#include "system_data.hpp"
namespace turismo {
// GTMAIN uses CAR.DAT, indexed by SYSTEM car id, with a second lighting bank.
// CARCADE.DAT is the separate, reduced showroom catalog used by GTOS.
class RaceCars {
public:
    explicit RaceCars(const std::filesystem::path&,const SystemData&);
    CarAsset load(unsigned car_id,unsigned bank) const;
    unsigned car_count() const{return count_;}
private:
    Archive archive_;
    unsigned count_;
};
}
