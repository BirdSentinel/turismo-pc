#pragma once
#include "system_data.hpp"
#include "car_database.hpp"
namespace turismo {
struct LicenseTargets {
    unsigned gold_ms,silver_ms,pass_ms;
    unsigned medal(unsigned time_ms) const;
};
struct LicenseDefinition {
    unsigned group,test,index,mode,car_id,course_id,laps;
    bool transmission_briefing;
    CarSettings car;
    LicenseTargets default_targets;
};
LicenseDefinition license_definition(const SystemData&,const CarDatabase&,unsigned group,unsigned test);
// Original evaluation reads the first two record times, including player records.
LicenseTargets license_targets(const LicenseDefinition&,std::span<const std::uint8_t> records);
}
