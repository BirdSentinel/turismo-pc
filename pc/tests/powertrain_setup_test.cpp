#include "powertrain_setup.hpp"
#include "drivetrain.hpp"
#include "car_parameter_setup.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" int curve_eval_i32(void*,int);
extern "C" int engine_calc_boost_clamped(void*,short,short);
extern "C" unsigned fixed_sqrt(unsigned,int);
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");CarDatabase db{std::filesystem::path(argv[1])};
    unsigned total=0,turbos=0;unsigned types=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){
        auto row=db.row(group,id);CarSettings settings{};std::copy_n(row.begin(),96,settings.begin());
        if(!(settings[0] || (settings[1]&15)))continue;
        try {
            auto spec=db.specification(settings);CarPhys car{};auto& cfg=car.cfg;cfg.mass=123456;
            initialize_powertrain(cfg,spec);
            check(cfg.mass==123456,"Powertrain initializer overwrote chassis");
            auto word=[&](unsigned p){return unsigned(spec[p])|(unsigned(spec[p+1])<<8);};
            check(cfg.gear_count==spec[42] && cfg.rev_limit>cfg.idle_rpm,"Gear count and RPM range");
            auto& curve=cfg.torque_curve;check(curve.count==spec[86],"Engine point count");
            check(reinterpret_cast<unsigned char*>(curve.xs)==reinterpret_cast<unsigned char*>(&cfg)+0x80,"Owned engine RPM samples");
            check(reinterpret_cast<unsigned char*>(curve.ys)==reinterpret_cast<unsigned char*>(&cfg)+0xc0,"Owned engine torque samples");
            for(unsigned p=0;p<curve.count;++p){
                check(curve.xs[p]==spec[52+p]*100*4096/60,"Original RPM units");
                check(curve_eval_i32(&curve,curve.xs[p])==curve.ys[p],"Initialized torque curve sampling");
            }
            for(unsigned gear=0;gear<=cfg.gear_count;++gear){
                check(cfg.c444[gear]==std::int64_t(word(24+2*gear))*word(40)*4096/1000000,"Original total transmission ratios");
                check(cfg.gear_ratio[gear]>0 && cfg.c49c[gear]>0,"Usable geared speed and inertia");
            }
            for(unsigned axle=0;axle<2;++axle){
                int width=(spec[104+axle]*10+5)*4096/1000;
                int radius=spec[102+axle]*127*8192/20000+width*spec[106+axle]*5/100;
                check(cfg.tire_radius[axle]==radius && cfg.inv_tire_radius[axle]==16777216/radius,"Original tire dimensions");
            }
            car.dt=1092;car.rpm=static_cast<short>((cfg.rev_limit+cfg.idle_rpm)/2);car.throttle=4096;
            car.f690=curve_eval_i32(&curve,car.rpm*4096/60);car.f694=10;
            auto set_short=[&](unsigned offset,short value){std::memcpy(reinterpret_cast<unsigned char*>(&car)+offset,&value,2);};
            set_short(0x7a4,car.rpm);set_short(0x7a6,car.rpm);set_short(0x7a0,4096);
            check(engine_torque(car)==car.f690,"Initialized engine full-throttle torque");
            car.throttle=0;check(engine_torque(car)==-car.f694,"Initialized engine braking");
            if(spec[45] && spec[376] && spec[377] && spec[378]){
                ++turbos;check(engine_calc_boost_clamped(&curve,spec[376]*100,spec[379]*100)>4096,"Original turbo curve initialized");
            }
            types|=1u<<cfg.drivetrain;++total;
            initialize_car_parameters(car,spec);
            check(cfg.mass==int(word(0x5a)*4) && cfg.inv_mass==16777216/cfg.mass,"Original chassis mass");
            check(cfg.susp_f.k_spring>0 && cfg.susp_r.k_spring>0,"Original suspension springs");
            check(cfg.susp_f.min_comp<cfg.susp_f.max_comp && cfg.susp_r.min_comp<cfg.susp_r.max_comp,"Suspension travel bounds");
            check(cfg.top_speed>0 && cfg.total_weight>0 && cfg.drag_k>=0,"Original road load and speed limit");
            check(cfg.torque_curve.count==spec[86] && cfg.gear_count==spec[42],"Complete initializer retains powertrain");
        }catch(const std::exception& e){throw std::runtime_error("group "+std::to_string(group)+" row "+std::to_string(id)+": "+e.what());}
    }
    check(total==803 && turbos>0 && (types&3)==3,"Powertrain inventory");
    for(unsigned value:{0u,1u,2u,3u,4095u,65536u,0x7fffffffu,0xffffffffu})for(int fraction=0;fraction<=6;++fraction){
        std::uint64_t root=fixed_sqrt(value,fraction),scaled=std::uint64_t(value)<<(fraction*2);
        check(root*root<=scaled && (root+1)*(root+1)>scaled,"Native original fixed square root");
    }
    auto spec=db.specification(db.settings("hprvn",1));CarPhys car{};
    initialize_car_parameters(car,spec,2,1);check(car.cfg.physics_mode==1,"Alternate physics configuration");
    for(unsigned offset:{0x56u,0x44u,0xb0u,0x11au,0x6eu}){
        auto bad=spec;bad[offset]=0;bool rejected=false;
        try{initialize_car_parameters(car,bad);}catch(const std::invalid_argument&){rejected=true;}
        check(rejected,"Malformed physics specification accepted");
    }
    std::cout<<"PASS: "<<total<<" complete original car parameter sets, "<<turbos<<" turbo configurations, RPM/torque curves, ratios, tires, chassis, suspension, aero, fixed sqrt and engine output.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
