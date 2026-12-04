#include "simulation_car_stats.hpp"
#include "car_charts.hpp"
#include "powertrain_setup.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
extern "C" {
int curve_eval_i32(void*,int);
int eval_engine_curve(void* curve,int x){return curve_eval_i32(curve,x);}
void compute_dyno_curve(void*,void*);
}
using namespace turismo;
int main(int argc,char** argv){try{
    if(argc!=2)throw std::runtime_error("Need data");CarDatabase database{std::filesystem::path(argv[1])};unsigned count=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=database.row_count(group);++id){
        auto row=database.row(group,id);CarSettings settings{};std::copy_n(row.begin(),96,settings.begin());
        if(!(settings[0] || (settings[1]&15)))continue;
        auto stats=simulation_car_stats(database,settings);auto spec=database.specification(settings);CarCfg cfg{};initialize_powertrain(cfg,spec);
        // Full output storage for the unchanged original chart routine.
        std::array<short,56> expected{};compute_dyno_curve(&cfg.torque_curve,expected.data());
        if(stats.peak_power!=expected[0] || stats.power_rpm!=expected[1] || stats.peak_torque!=expected[2] || stats.torque_rpm!=expected[3])throw std::runtime_error("Dyno peaks differ from original C");
        if(stats.mass_kg!=(spec[90]|(unsigned(spec[91])<<8)))throw std::runtime_error("Mass does not include fitted parts");
        auto charts=car_charts(database,settings);const auto& curve=charts.dyno.curve;
        if(curve.n_points!=expected[5] || curve.peak_power!=expected[0] || curve.peak_power_rpm!=expected[1] || curve.peak_torque!=expected[2] || curve.peak_torque_rpm!=expected[3])throw std::runtime_error("Chart dyno peaks/count differ");
        for(unsigned i=0;i<curve.n_points;++i)if(curve.rpm[i]!=expected[6+i] || curve.power[i]!=expected[22+i] || curve.torque[i]!=expected[38+i])throw std::runtime_error("Chart sampled curve differs from original");
        if(charts.gears.num_gears!=spec[42] || charts.gears.rpm_lo[0]!=1000 || charts.gears.rpm_hi[charts.gears.num_gears-1]!=cfg.rev_limit)throw std::runtime_error("Chart gear/RPM range differs");
        if(charts.dyno.max_rpm!=cfg.rev_limit || charts.dyno.max_power!=curve.peak_power || charts.dyno.max_torque!=curve.peak_torque)throw std::runtime_error("Chart axes lost measured bounds");
        for(int i=0;i<charts.gears.num_gears;++i)if(charts.gears.speed_hi[i]<=charts.gears.speed_lo[i])throw std::runtime_error("Invalid gear chart speed range");
        ++count;
    }
    if(count!=803)throw std::runtime_error("Incomplete configuration coverage");
    std::cout<<"PASS: "<<count<<" fitted configurations match original US dyno power/torque peaks and RPM, tuned mass\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
