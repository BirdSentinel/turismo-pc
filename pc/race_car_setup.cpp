#include "race_car_setup.hpp"
#include "course_surface.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace {const turismo::RaceCourseAssets* placement_course=nullptr;}
extern "C" {
extern volatile int frame_rate;
extern char native_drive_aids[5][24];
int g_gtmain_ai_handicap_global_scale=4096;
int g_gtmain_phys_dt_fixed=1092;
int g_gtmain_tire_temp_max=0,g_gtmain_tire_temp_cold_min=0;
unsigned short g_gtmain_tire_cold_grip_loss_q12[2]={0,0};
int car_place(CarPhys*,int,int,int,int,int);
void car_reset(int);
void car_reset_heading(CarPhys*);
void car_reset_tires(CarPhys*);
void car_set_control_mode(CarPhys*,int);
void car_set_transmission_mode(CarPhys*,int);
void car_update_time_step(void*);
struct PlacementSurface {unsigned char attributes[4];unsigned short sector,pad;int pos[3],height;};
static_assert(sizeof(PlacementSurface)==24);
void native_placement_surface(PlacementSurface* query){
    const auto& course=*placement_course;
    auto surface=turismo::query_course_surface(course,query->sector,{query->pos[0],query->pos[1],query->pos[2]});
    std::copy(surface.attributes.begin(),surface.attributes.end(),query->attributes);query->attributes[3]=0;
    query->sector=static_cast<unsigned short>(surface.sector);query->height=surface.height;
}
int native_placement_distance(int sector,int* position){return turismo::course_distance(*placement_course,sector,{position[0],position[1],position[2]});}
}
namespace turismo {
static_assert(offsetof(CarSlot,phys)+0x7c0<=offsetof(CarSlot,world_pos));
namespace {
int scale(int value,int shift){
    if(shift<-30 || shift>20)throw std::runtime_error("Invalid grid model scale");
    return shift>=0?static_cast<int>(std::int64_t(value)*(std::int64_t(1)<<shift)):value>>-shift;
}
}
void place_race_car(CarSlot& slot,const RaceCourseAssets& course,const CarModel& model,CarSpecification spec,
                    unsigned grid_slot,int transmission,int handling,int rate,int control_mode){
    if(grid_slot>=16 || model.lods.empty() || transmission<0 || transmission>1 || handling<0 || handling>1 || rate<2 || rate>240 || (control_mode!=0 && control_mode!=2))
        throw std::invalid_argument("Invalid race car placement");
    const auto& bounds=model.lods.front();
    auto set_word=[&](unsigned at,unsigned value){spec[at]=std::uint8_t(value);spec[at+1]=std::uint8_t(value>>8);};
    // car_model_half_extents: original model dimensions overwrite the spec.
    set_word(8,std::uint32_t(scale(bounds.bbox_max.z,bounds.shift-16)*125)>>9);
    set_word(10,std::uint32_t(-scale(bounds.bbox_min.z,bounds.shift-16)*125)>>9);
    auto position=course.grid_positions[grid_slot];int yaw=course.grid_angle;
    int front=scale(bounds.bbox_max.z,bounds.shift-12);
    position[0]-=static_cast<int>((std::int64_t(front)*fixed_sin(yaw))>>12);
    position[2]-=static_cast<int>((std::int64_t(front)*fixed_cos(yaw))>>12);
    auto sector=update_course_sector(course,find_course_sector(course,course.grid_origin),position);
    auto surface=query_course_surface(course,sector,{position[0],0x640000,position[2]});
    if(!surface.polygon)throw std::runtime_error("Starting grid has no drivable surface");
    slot={};slot.flags=1;slot.finish_time=0xffffffffu;slot.driver=control_mode==0?1:0;auto& car=slot.phys;
    initialize_car_parameters(car,spec,control_mode,handling);car_set_control_mode(&car,control_mode);
    struct Context {Context(const RaceCourseAssets& c){placement_course=&c;}~Context(){placement_course=nullptr;}} context(course);
    car_place(&car,sector,position[0]>>4,position[2]>>4,fixed_sin(yaw),fixed_cos(yaw));
    car_reset_heading(&car);car_reset(reinterpret_cast<int>(&car));car_reset_tires(&car);
    frame_rate=rate;g_gtmain_phys_dt_fixed=65536/rate;car_update_time_step(&car);
    car_set_transmission_mode(&car,transmission);
    car.f6ac=native_drive_aids[car.cfg.drivetrain];car.f77c=car.f780=car.cfg.top_speed;
    car.ai_pace_scale=4096;car.lap=car.course_dist<course.lap_length/2?1:0;car.rank=1;
    slot.track_pos=static_cast<unsigned short>(car.course_sector);
}
}
