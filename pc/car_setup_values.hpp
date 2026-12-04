#pragma once
#include "car_database.hpp"
#include "setup_sliders.hpp"
namespace turismo {
enum class CarSetupKind {SpringRate,RideHeight,Damper,Camber,Stabilizer,BrakeBalance,TurboBoost,GearRatios,Downforce};
// Empty means the required adjustable part is absent.
std::vector<SetupSliderValue> car_setup_values(const CarDatabase&,const CarSettings&,CarSetupKind);
void apply_car_setup_values(const CarDatabase&,CarSettings&,CarSetupKind,std::span<const short> values);
class CarSetupEditor {
public:
    CarSetupEditor(const CarDatabase&,CarSettings&,CarSetupKind);
    SetupSliderStep update(std::uint16_t pressed=0,std::uint16_t held=0,std::uint16_t repeated=0);
    const SetupSliders& sliders()const{return sliders_;}
    CarSetupKind kind()const{return kind_;}
    CarSettings preview()const;
private:
    const CarDatabase& db_;CarSettings& car_;CarSetupKind kind_;SetupSliders sliders_;
};
}
