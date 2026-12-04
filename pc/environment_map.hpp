#pragma once
#include "model_renderer.hpp"
namespace turismo {
CarModelLod environment_geometry(const CarModelLod&,const ModelView&,unsigned level,unsigned page=0x3d,unsigned clut=0x7c38,int origin_x=64,int origin_y=64);
}
