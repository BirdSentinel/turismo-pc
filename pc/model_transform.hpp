#pragma once
#include "model_renderer.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace turismo {
// Original body/shadow normalization shared by race and menu callers. Body
// positions use thirteen bits; shadows use twelve (extra_bits=0).
inline ModelView normalized_model_view(const FixedMatrix& camera,const FixedMatrix& object,
        const LongVector& relative,int mesh_shift,int extra_bits=1){
    if(mesh_shift<0 || mesh_shift>30 || extra_bits<0 || extra_bits>1)throw std::invalid_argument("Invalid model normalization");
    std::uint32_t extent=0;for(auto component:relative)extent|=static_cast<std::uint32_t>(std::abs(std::int64_t(component)));
    int bits=-1;for(auto value=extent;value;value>>=1)++bits;
    bits=std::max(bits,mesh_shift+extra_bits);
    const unsigned matrix_shift=unsigned(bits-mesh_shift-extra_bits)&31;
    const int position_shift=std::max(bits-12-extra_bits,0);
    ModelView view;view.rotation=matrix_multiply(camera,object);
    for(auto& coefficient:view.rotation)coefficient>>=matrix_shift;
    ShortVector reduced{};for(unsigned i=0;i<3;++i)reduced[i]=static_cast<std::int16_t>(relative[i]>>position_shift);
    {
        auto inverse=matrix_transpose(object);
        for(auto& coefficient:inverse)coefficient=static_cast<std::int16_t>(std::clamp(-int(coefficient),-32768,32767));
        view.backface_camera_origin=rotate_short(inverse,reduced);
        view.backface_mode=extra_bits==1?ModelBackface::Body:ModelBackface::World;
    }
    for(unsigned row=0;row<3;++row){
        std::int64_t dot=0;for(unsigned col=0;col<3;++col)dot+=int(camera[row*3+col])*int(reduced[col]);
        // Negate camera Y before Q12 rounding and saturating the IR result.
        int component=int(std::clamp<std::int64_t>((row==1?-dot:dot)>>12,-32768,32767));
        view.translation[row]=row==1?-component:component;
    }
    // Precise-mode equivalent: the same camera-space units (positions >>
    // position_shift) without the matrix/position shifts' truncation.
    view.has_precise=true;
    {
        const double position_scale=std::ldexp(1.0,-position_shift);
        const double matrix_scale=std::ldexp(1.0,-int(matrix_shift))/(4096.0*4096.0);
        for(unsigned row=0;row<3;++row){
            double translation=0;
            for(unsigned k=0;k<3;++k)translation+=double(camera[row*3+k])*double(relative[k])*position_scale/4096.0;
            view.precise_translation[row]=translation;
            for(unsigned col=0;col<3;++col){
                double sum=0;for(unsigned k=0;k<3;++k)sum+=double(camera[row*3+k])*double(object[k*3+col]);
                view.precise_rotation[row*3+col]=sum*matrix_scale;
            }
        }
    }
    view.body_projection=true;view.ordering_depth_scale=std::ldexp(1.0,position_shift-8);view.ordering_bucket_size=32;
    return view;
}
}
