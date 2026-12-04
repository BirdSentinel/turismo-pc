#include "car_charts.hpp"
#include "powertrain_setup.hpp"
extern "C" {
void native_chart_compute_dyno_curve(void*,DynoCurve*);
void car_build_transmission(void*,void*,void*,int);
void build_gear_chart(void*,void*,GearChart*);
void dyno_bounds_reset(DynoData*);
void dyno_bounds_update(DynoData*,GearChart*,DynoCurve*);
}
namespace turismo {
CarCharts car_charts(const CarDatabase& db,const CarSettings& car){
    auto spec=db.specification(car);CarCfg cfg{};initialize_powertrain(cfg,spec);
    // Chart transmission uses the original mode 0, not live physics mode 1.
    alignas(4) unsigned char transmission[160]{};
    car_build_transmission(spec.data(),transmission,&cfg.torque_curve,0);
    CarCharts result;
    native_chart_compute_dyno_curve(&cfg.torque_curve,&result.dyno.curve);
    build_gear_chart(transmission,&cfg.torque_curve,&result.gears);
    dyno_bounds_reset(&result.dyno);
    dyno_bounds_update(&result.dyno,&result.gears,&result.dyno.curve);
    return result;
}
}
