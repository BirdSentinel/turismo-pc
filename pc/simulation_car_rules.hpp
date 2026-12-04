#pragma once
#include "car_database.hpp"
namespace turismo {
enum class RaceCarFilter {Nationality,Drivetrain,SpecialCar,Lightweight,RacingModified};
// Settings are in the native save representation (one-based base model ID).
bool matches_race_filter(const CarDatabase&,const CarSettings&,RaceCarFilter,int value=0);
bool has_fitted_race_parts(const CarSettings&);
}
