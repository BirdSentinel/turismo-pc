#pragma once
#include "body_pose.hpp"
#include "course_renderer.hpp"
namespace turismo {
struct RaceCarPose {
    LongVector position{},ground_position{},previous_position{},delta{};
    FixedMatrix rotation=identity_rotation,ground_rotation=identity_rotation;
    ShortVector angles{};
    std::array<LongVector,4> wheels{};
    int skid_level{};
    unsigned light_clut_offset{};
    unsigned environment_fade{};
};
void update_race_car_pose(RaceCarPose&,CarSlot&,const CarModel&);
// First slots from GTMAIN car_loader_tables; menus use different bindings.
struct RaceCarTexture {unsigned page=7,clut=0x4014;};
struct RaceCarDetail {int body=-1,wheels=-1;};
RaceCarDetail select_race_car_detail(const CarModel&,const RaceCarPose&,const CourseView&,bool followed);
ModelDrawStats append_race_car(ModelDrawQueue&,const CarModel&,const CarPhys&,const RaceCarPose&,const CourseView&,bool followed,RaceCarTexture={});
unsigned race_environment_level(const RaceCarPose&,const CourseView&);
ModelView race_body_model_view(const RaceCarPose&,const CourseView&,int mesh_shift);
ModelView race_shadow_model_view(const RaceCarPose&,const CourseView&,int mesh_shift);
ModelDrawStats append_race_car_shadow(ModelDrawQueue&,const CarModel&,const RaceCarPose&,const CourseView&,unsigned lod=0);
ModelDrawStats append_race_car_body(ModelDrawQueue&,const CarModel&,const RaceCarPose&,const CourseView&,unsigned lod=0,RaceCarTexture={});
ModelDrawStats append_race_car_wheels(ModelDrawQueue&,const CarPhys&,const RaceCarPose&,const CourseView&,unsigned lod=0,RaceCarTexture={});
}
