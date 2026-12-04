#pragma once
#include "race_car_assets.hpp"
#include "car_database.hpp"
#include "showroom.hpp"
#include <optional>
namespace turismo {
class SimulationPreview {
public:
    SimulationPreview(const std::filesystem::path&,const SystemData&,const CarDatabase&);
    void load(const CarSettings&);
    ShowroomStats draw(PrimitiveRenderer&,bool info=false,bool racing_shop=false,bool selling=false,bool washing=false,int spin=5);
    unsigned model_id()const{return id_;}
    unsigned color()const{return color_;}
    int yaw()const{return yaw_;}
private:
    const SystemData& system_;const CarDatabase& database_;RaceCars cars_;
    std::optional<CarAsset> asset_;unsigned id_=~0u,color_=0;int yaw_=-100;
    Bytes environment_;unsigned dirt_=0;
};
}
