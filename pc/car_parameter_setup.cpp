#include "car_parameter_setup.hpp"
#include <bit>
#include <cstring>
#include <stdexcept>
extern "C" {
void car_build_physics_params(void*,void*,int,int,int);
int native_count_leading_zeros(unsigned int value){return std::countl_zero(value);}
}
namespace turismo {
static_assert(offsetof(CarPhys,after_cfg_gap)==offsetof(CarPhys,cfg)+sizeof(CarCfg));
void initialize_car_parameters(CarPhys& car,CarSpecification spec,int control_mode,int physics_mode){
    auto need=[](bool ok){if(!ok)throw std::invalid_argument("Invalid chassis/tire specification");};
    auto word=[&](unsigned p){return unsigned(spec[p])|(unsigned(spec[p+1])<<8);};
    need(control_mode>=0 && control_mode<=4 && physics_mode>=0 && physics_mode<=1);
    auto count=[&](unsigned p,unsigned max){need(spec[p]>=2 && spec[p]<=max);};
    count(0x44,6);count(0x8e,8);count(0x9f,8);
    for(unsigned p:{0xb0u,0xc3u,0xd6u,0xe9u,0xfcu,0x109u})count(p,6);
    for(unsigned p:{0x11au,0x123u,0x12cu,0x135u})count(p,4);
    for(unsigned p:{0x57u,0x58u,0x59u,0x6eu,0x7au,0x72u,0x76u,0x7eu,0x82u})need(spec[p]>0);
    for(unsigned p:{0x72u,0x76u,0x7eu,0x82u})need(spec[p+2]!=spec[p]);
    need(word(0x10)>0 && word(0x14)>0 && word(0x16)>0);
    need(word(0x5a)*4>(spec[0x71]+spec[0x7d])*2 && (spec[0x60] || spec[0x61]));
    // Validate the powertrain before invoking the original complete builder.
    initialize_powertrain(car.cfg,spec);
    std::memset(&car.cfg,0,sizeof(car.cfg));std::memset(car.after_cfg_gap,0,sizeof(car.after_cfg_gap));
    car_build_physics_params(&car.cfg,spec.data(),control_mode,1,physics_mode);
}
}
