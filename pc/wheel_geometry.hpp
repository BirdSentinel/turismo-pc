#pragma once
#include "car_assets.hpp"
#include "model_renderer.hpp"
namespace turismo {
// Assemble the original body and all four original wheel meshes in the body's
// coordinate units so their packets share one ordering pass.
CarModelLod car_geometry(const CarModel&,unsigned body_lod=0,int bank=0,int steer=0,int spin=0,unsigned wheel_lod=0);
CarModelLod wheel_geometry(unsigned lod=0);
ModelView wheel_camera_view(const FixedMatrix& camera,const FixedMatrix& wheel,const LongVector& relative,int radius);
ModelView car_showroom_view(const CarModel&,int yaw,int center_x=160,int center_y=148,int focal=570,unsigned body_lod=0,int pitch=-96);
// Rebase original ground shadow vertices into the assembled body's space.
void append_car_shadow(CarModelLod&,const CarModel&);
}
