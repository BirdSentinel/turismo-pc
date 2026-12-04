#include "license_catalog.hpp"
#include <stdexcept>
namespace {
#include "../src/GTMAIN/license_test_info.h"
#include "../src/GTMAIN/gtmain_license_tests.inc"
#include "generated/native/license_default_times.hpp"
}
namespace turismo {
unsigned LicenseTargets::medal(unsigned time)const{
    if(time>pass_ms)return 0;
    if(time>silver_ms)return 1;
    if(time>gold_ms)return 2;
    return 3;
}
LicenseDefinition license_definition(const SystemData& system,const CarDatabase& db,unsigned group,unsigned test){
    if(group>=3 || test>=8)throw std::out_of_range("License class/test");
    const auto& source=k_gtmain_license_test_tables[group][test];
    if(source.mode<1 || source.mode>4 || source.time_limit<=0 || source.test_index!=int(group*8+test))throw std::runtime_error("Invalid original license definition");
    LicenseDefinition result{group,test,unsigned(source.test_index),unsigned(source.mode),system.car_index(source.car),system.course_index(source.course),source.mode==4?5u:1u,source.transmission_briefing!=0};
    // license_setup clears the six-byte selection and calls START_GTOS.
    // load_arcade_player_car_gtmain therefore uses CARINF group 1.
    result.car=db.settings(source.car,1);result.car[92]=result.car[93]=result.car[94]=0;
    result.car[1]&=15;
    const auto* times=k_boot_default_record_times[group][test];
    result.default_targets={unsigned(times[0]),unsigned(times[1]),unsigned(source.time_limit)};
    return result;
}
LicenseTargets license_targets(const LicenseDefinition& test,std::span<const std::uint8_t> records){
    if(records.size()!=8*28)throw std::invalid_argument("License records require eight entries");
    auto read=[&](unsigned at){unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(records[at+i])<<(i*8);return value;};
    unsigned silver=read(40),gold=read(12);
    if(!silver)silver=test.default_targets.pass_ms;
    if(!gold)gold=silver;
    return {gold,silver,test.default_targets.pass_ms};
}
}
