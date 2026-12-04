#include "wall_collision.hpp"
#include <stdexcept>
#include <cassert>
namespace {const turismo::RaceCourseAssets* active_course=nullptr;}
extern "C" {
short native_wall_countdown=0;
unsigned char g_gtmain_coll_corner_valid[2][6][5][4]{};
int g_gtmain_coll_local_corners[2][6][5][4][2]{};
short g_gtmain_coll_toi_frac[6][5]{};
unsigned char g_gtmain_coll_contact_edge[6][5]{},g_gtmain_coll_contact_face[6][5]{};
int g_gtmain_coll_buf_idx=1;
void car_collision_reset();
void car_collision_project_corners(CarSlot*,int);
void car_collision_detect_pairs(CarSlot*,int);
void car_collision_resolve(CarSlot*,int);
void car_collision_reproject_hits(CarSlot*,int);
void car_collision_separate(CarSlot*,int);
void car_clear_proximity(CarPhys*);
int car_update_proximity(CarPhys*,CarPhys*);
void native_update_wall_collision(CarPhys*,int*);
int car_probe_wall_hits(CarPhys* car,int* out_t,int* out_idx){
    assert(active_course);
    int current=car->edge_side,previous=1-current,mask=0,best=4096,index=0;
    for(unsigned i=0;i<4;++i){
        turismo::WallSweep probe;
        probe.from={car->edge[previous][i].x*16,car->edge[previous][i].z*16};
        probe.to={car->edge[current][i].x*16,car->edge[current][i].z*16};
        turismo::probe_course_walls(*active_course,car->course_sector,probe);
        if(probe.fraction!=4096){mask|=1<<i;
            if(probe.fraction<best){best=probe.fraction;index=i;car->hit_nz=probe.hit_nz;car->hit_nx=probe.hit_nx;}
        }
    }
    *out_t=best;*out_idx=index;return mask;
}
}
namespace turismo {
void reset_car_collisions(){car_collision_reset();}
void advance_course_collisions(const RaceCourseAssets& course,std::span<CarSlot> cars,std::span<const PhysicsDelta> deltas,bool countdown,bool between_cars){
    if(cars.size()>6 || cars.size()!=deltas.size())throw std::invalid_argument("Invalid collision car count");
    for(auto& slot:cars)if(slot.phys.course_sector>=course.blocks.size() || slot.phys.edge_side>1)
        throw std::invalid_argument("Invalid collision car state");
    if(active_course)throw std::logic_error("Nested wall collision pass");
    struct Scope {~Scope(){active_course=nullptr;}} scope;active_course=&course;
    native_wall_countdown=countdown;
    if(between_cars && !countdown)for(auto& car:cars)car_clear_proximity(&car.phys);
    for(unsigned i=0;i<cars.size();++i){auto& car=cars[i].phys;car.collision_flags=0;
        if(countdown)continue; // step_race_physics skips the entire move during countdown.
        auto delta=deltas[i];native_update_wall_collision(&car,delta.data());
    }
    if(between_cars && !countdown){
        int count=static_cast<int>(cars.size());
        car_collision_project_corners(cars.data(),count);car_collision_detect_pairs(cars.data(),count);
        car_collision_resolve(cars.data(),count);car_collision_reproject_hits(cars.data(),count);
        car_collision_separate(cars.data(),count);
        // Preserve update_car_collisions' argument order as well as pair order:
        // the second car's fixed-point projections are negated after rounding.
        for(unsigned i=0;i<cars.size();++i)for(unsigned j=i+1;j<cars.size();++j)car_update_proximity(&cars[i].phys,&cars[j].phys);
    }
}
}
