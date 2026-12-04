#include "wall_collision.hpp"
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace turismo;
extern "C" void car_update_corners(CarPhys*);
extern "C" void car_clear_proximity(CarPhys*);
extern "C" int car_update_proximity(CarPhys*,CarPhys*);
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system(argv[1]);CarDatabase database(argv[1]);
    auto request=resolve_race(system,{});RaceCourseAssets course(argv[1],request.course_id);
    RaceCars models(argv[1],system);auto model=models.load(request.car_id,system.course_car_banks[request.course_id]);
    auto spec=load_race_car_specification(database,request);std::array<CarSlot,2> cars{};
    auto init=[&](int side,int height,bool disabled){
        reset_car_collisions();
        for(auto& car:cars)place_race_car(car,course,model.model,spec.specification,0,0,0,30);
        auto& rear=cars[0].phys;auto& lead=cars[1].phys;
        int spacing=rear.cfg.front_len+lead.cfg.rear_len+20000;
        for(unsigned j=0;j<2;++j){
            // Original build_euler_basis stores forward in axis_x, lateral in axis_y.
            lead.pos[j]+=int((std::int64_t(rear.axis_x[j])*spacing+std::int64_t(rear.axis_y[j])*side)/4096);
            rear.vel[j]=int(std::int64_t(rear.axis_x[j])*200000/4096);
            lead.vel[j]=int(std::int64_t(lead.axis_x[j])*40000/4096);
        }
        lead.pos[2]+=height;lead.f7ab=disabled;
        for(auto& slot:cars){auto& car=slot.phys;
            car.edge_side=0;car_update_corners(&car);car.edge_side=1;car_update_corners(&car);
        }
    };
    int peak_impact=0;
    auto simulate=[&](bool countdown){unsigned hits=0;peak_impact=0;
        for(unsigned frame=0;frame<24;++frame){std::array<PhysicsDelta,2> deltas{};
            for(unsigned i=0;i<2;++i)for(unsigned j=0;j<2;++j)deltas[i][j]=int(std::int64_t(cars[i].phys.vel[j])*cars[i].phys.dt/65536);
            advance_course_collisions(course,cars,deltas,countdown,true);
            for(auto& car:cars){if(car.phys.collision_flags&2)++hits;peak_impact=std::max(peak_impact,int(car.phys.impact));}
        }
        return hits;
    };
    init(1000,0,false);int initial_speed=cars[0].phys.vel[0]+cars[0].phys.vel[1];
    auto hits=simulate(false);check(hits>0,"Rear impact was not detected");
    check(cars[0].phys.vel[0]+cars[0].phys.vel[1]!=initial_speed,"Impact did not change rear velocity");
    check(peak_impact>0,"Impact strength missing");
    init(0,20000,false);check(simulate(false)==0,"Vertically separated cars collide");
    init(50000,0,false);check(simulate(false)==0,"Separate lanes collide");
    init(0,0,true);check(simulate(false)==0,"Collision-disabled car collides");
    init(0,0,false);auto start=cars[0].phys.pos[1];check(simulate(true)==0 && cars[0].phys.pos[1]==start,"Countdown collision moves cars");
    // update_car_collisions visits pairs in increasing entry order. The
    // fixed-point projections and overwritten proximity zones are ordered.
    unsigned proximity_values=0;
    std::uint32_t random=0x9e3779b9;auto next=[&](){random=random*1664525u+1013904223u;return random;};
    for(unsigned sample=0;sample<256;++sample){
        std::array<CarSlot,6> field{};std::array<PhysicsDelta,6> deltas{};reset_car_collisions();
        for(unsigned i=0;i<6;++i){
            place_race_car(field[i],course,model.model,spec.specification,i,0,0,30);
            auto& car=field[i].phys;
            if(i){car.pos[0]=field[0].phys.pos[0]+int(next()%80001)-40000;car.pos[1]=field[0].phys.pos[1]+int(next()%80001)-40000;}
            const int angle=course.grid_angle+int(next()%513)-256;
            car.axis_x[0]=fixed_sin(angle);car.axis_x[1]=fixed_cos(angle);
            car.axis_y[0]=fixed_cos(angle);car.axis_y[1]=-fixed_sin(angle);
            car.fwd_speed=150000+sample*977+i*7000;
            for(unsigned axis=0;axis<2;++axis)car.vel[axis]=int(std::int64_t(car.axis_x[axis])*car.fwd_speed/4096);
            car.edge_side=0;car_update_corners(&car);car.edge_side=1;car_update_corners(&car);
        }
        advance_course_collisions(course,field,deltas,false,true);
        auto expected=field;
        for(auto& car:expected)car_clear_proximity(&car.phys);
        for(unsigned i=0;i<6;++i)for(unsigned j=i+1;j<6;++j)car_update_proximity(&expected[i].phys,&expected[j].phys);
        for(unsigned i=0;i<6;++i)check(std::memcmp(reinterpret_cast<const char*>(&field[i].phys)+0x710,
            reinterpret_cast<const char*>(&expected[i].phys)+0x710,14)==0,"Original ordered threat/zones/slipstream mismatch");
        for(const auto& car:expected)for(unsigned at=0x710;at<0x71e;++at)proximity_values+=reinterpret_cast<const unsigned char*>(&car.phys)[at]!=0;
    }
    check(proximity_values>100,"Proximity fixtures did not exercise nearby cars");
    std::cout<<"PASS: original moving rear impact, velocity response, height/lane/disabled exclusions, countdown and 256 ordered six-car proximity states\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
