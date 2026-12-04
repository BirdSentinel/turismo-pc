#pragma once
#include "car_database.hpp"
#include "../include/gear_chart.h"
#include "../src/GTMAIN/dyno_format.h"
namespace turismo {
struct CarCharts {DynoData dyno{};GearChart gears{};};
CarCharts car_charts(const CarDatabase&,const CarSettings&);
}
