#include "simulation_car_stats.hpp"
#include "powertrain_setup.hpp"
extern "C" int curve_eval_i32(void*,int);
namespace turismo {
SimulationCarStats simulation_car_stats(const CarDatabase& database,const CarSettings& settings){
    auto specification=database.specification(settings);CarCfg cfg{};initialize_powertrain(cfg,specification);
    SimulationCarStats result;result.mass_kg=specification[90]|(unsigned(specification[91])<<8);
    result.drivetrain=database.row(13,(settings[0]|(unsigned(settings[1])<<8))&4095)[138];
    auto& curve=cfg.torque_curve;
    // Original US compute_dyno_curve: sample every 100 RPM, retaining its
    // integer rounding and first maximum. Only peaks are needed by this page.
    int start=((curve.xs[0]*60/4096+50)/100)*100;
    for(int rpm=start;rpm<=cfg.rev_limit;rpm+=100){
        int raw=curve_eval_i32(&curve,rpm*4096/60);
        int torque=(raw*10/39)*72329/10000;
        int kgm=int((std::int64_t(raw)*4096)/40141);
        auto product=std::int64_t(kgm)*rpm;if(product<0)product+=4095;
        int power=int((std::int64_t(int(product>>12))*4096)/2864)*1000/1014;
        if(power>result.peak_power){result.peak_power=power;result.power_rpm=rpm;}
        if(torque>result.peak_torque){result.peak_torque=torque;result.torque_rpm=rpm;}
    }
    return result;
}
}
