#include "suspension.hpp"
#include <bit>
#include <stdexcept>
namespace {std::span<const int> headings;}
extern "C" {
volatile int frame_rate=60;
void update_car_suspensions(CarSlot*,int);
void native_set_suspension_dt(int);
int native_pit_heading(int index){return headings[static_cast<unsigned>(index)];}
int atan2_long(int x,int y){
    auto bits=std::uint32_t(y^(y>>31))|std::uint32_t(x^(x>>31));
    int shift=18-std::countl_zero(bits);
    if(shift>0){x>>=shift;y>>=shift;}
    return static_cast<short>(atan2_short(static_cast<short>(x),static_cast<short>(y)));
}
int dot_long_short(int* v,short* s){
    std::int64_t sum=0;for(unsigned i=0;i<3;++i)sum+=std::int64_t(v[i])*s[i];
    return static_cast<std::int32_t>(sum>>12);
}
}
namespace turismo {
void step_suspension(std::span<CarSlot> cars,int rate,std::span<const int> pit_headings){
    if(cars.size()>6 || rate<2)throw std::invalid_argument("Invalid suspension frame parameters");
    for(auto& slot:cars){auto& car=slot.phys;if(car.state==4)continue;
        if(!car.axis_z[2])throw std::invalid_argument("Suspension requires nonzero vertical axis");
        if(car.timer_0c>=2 && car.timer_0c>=rate/2 && car.timer_0c<rate*5-rate/2 && unsigned(car.f69f)>=pit_headings.size())
            throw std::invalid_argument("Missing initialized pit heading");
    }
    frame_rate=rate;headings=pit_headings;
    // Dynamics leaves the final car's step time in the first scratch word.
    native_set_suspension_dt(cars.empty()?0:cars.back().phys.dt);
    update_car_suspensions(cars.data(),static_cast<int>(cars.size()));headings={};
}
}
