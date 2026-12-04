#include "powertrain_setup.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
void engine_build_torque_curve(void*,void*,void*);
void car_build_transmission(void*,void*,void*,int);
}
namespace turismo {
static_assert(offsetof(CarCfg,torque_curve)==0x74);
static_assert(offsetof(CarCfg,rev_limit)==0x100);
static_assert(offsetof(CarCfg,drivetrain)==0x420);
static_assert(offsetof(CarCfg,c49c)==0x49c);
void initialize_powertrain(CarCfg& cfg,CarSpecification specification) {
    auto& s=specification;
    auto need=[](bool ok){if(!ok)throw std::invalid_argument("Invalid engine/transmission specification");};
    auto word=[&](unsigned p){return unsigned(s[p])|(unsigned(s[p+1])<<8);};
    const unsigned count=s[86],gears=s[42];
    if(!(count>=2 && count<=16 && gears>=1 && gears<=7 && s[43]>0 && word(40)>0))throw std::invalid_argument("Invalid engine/transmission counts or inertia: points="+std::to_string(count)+", gears="+std::to_string(gears)+", flywheel="+std::to_string(s[43])+", final="+std::to_string(word(40)));
    for(unsigned i=0;i<=gears;++i)if(!(word(24+2*i)>0 && word(24+2*i)<32768))throw std::invalid_argument("Invalid original gear ratio");
    need(s[52+count-1]>0);
    for(unsigned i=1;i<count;++i)if(s[52+i]<s[51+i])throw std::invalid_argument("Descending engine curve RPM");
    if(!(s[138]<=3 && (s[138]!=2 || s[81]<=3)))throw std::invalid_argument("Invalid drivetrain type "+std::to_string(s[138])+" AWD "+std::to_string(s[81]));
    for(unsigned i=0;i<2;++i)need(s[102+i]>0);
    auto* bytes=reinterpret_cast<unsigned char*>(&cfg);
    // Both original builders install pointers into these fixed native slices.
    std::memset(bytes+0x74,0,176);std::memset(bytes+0x420,0,160);
    engine_build_torque_curve(s.data(),&cfg.torque_curve,nullptr);
    car_build_transmission(s.data(),bytes+0x420,&cfg.torque_curve,1);
}
}
