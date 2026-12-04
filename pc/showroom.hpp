#pragma once
#include "wheel_geometry.hpp"
namespace turismo {
struct ShowroomOptions {
    int yaw=0xe00,center_x=160,center_y=148,focal=570;
    unsigned texture_page=21,clut=0x4018;
    unsigned environment_page=0x3d,environment_clut=0x7c38;
    int environment_fade=0;
    int floor_scale=4096,pitch=-96;
    int viewport_x=0,viewport_y=0,viewport_width=320,viewport_height=240,frustum_margin=64;
    bool reflection=true,floor=true,clear=true,environment=true;
};
struct ShowroomStats {ModelDrawStats car,reflection,floor;};
ModelView showroom_body_view(const CarModel&,const ShowroomOptions&,bool reflected=false);
ModelView showroom_shadow_view(const CarModel&,const ShowroomOptions&);
// Center followed by 65 rim vertices, including the final closing vertex.
std::array<std::uint32_t,66> showroom_floor_points(const ShowroomOptions&);
ModelDrawStats draw_showroom_floor(PrimitiveRenderer&,const ShowroomOptions&);
// Original showroom pass order: mirrored car, additive floor disc, then the
// real car and its opaque ground-shadow mesh in a shared ordering pass.
ShowroomStats draw_showroom(PrimitiveRenderer&,const CarModel&,const ShowroomOptions& = {});
}
