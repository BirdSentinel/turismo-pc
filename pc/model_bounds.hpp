#pragma once
#include "model_renderer.hpp"
#include "sky_projection.hpp"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
namespace turismo {
enum class ModelBoxVisibility {Inside,Clipped,Outside};
inline std::array<ShortVector,4> model_clip_planes(const ModelView& view,int margin_x,int margin_y){
    if(view.focal<=0 || view.subdivision_width<=0 || view.subdivision_height<=0)
        throw std::invalid_argument("Invalid course frustum");
    // camera_build_horiz/vert_planes normalize their two-component vectors
    // with an integer square root after raising the largest component to 4096.
    auto normal=[](int x,int y){
        int n=std::max(std::abs(x),std::abs(y));
        while(n<4096){n*=2;x*=2;y*=2;}
        unsigned value=unsigned(x*x)+unsigned(y*y),root=0,bit=1u<<30;
        while(bit>value)bit>>=2;
        while(bit){if(value>=root+bit){value-=root+bit;root=(root>>1)+bit;}else root>>=1;bit>>=2;}
        return std::array<int,2>{int(std::int64_t(x)*4096/root),int(std::int64_t(y)*4096/root)};
    };
    auto left=normal(-view.center_x-margin_x,view.focal);
    auto right=normal(view.subdivision_width-view.center_x+margin_x,view.focal);
    auto top=normal(-view.center_y-margin_y,view.focal);
    auto bottom=normal(view.subdivision_height-view.center_y+margin_y,view.focal);
    // Native model space has upward-positive Y; the original camera's
    // vertical planes operate on downward-positive projected camera Y.
    return {{{std::int16_t(left[1]),0,std::int16_t(-left[0])},
             {std::int16_t(-right[1]),0,std::int16_t(right[0])},
             {0,std::int16_t(-top[1]),std::int16_t(-top[0])},
             {0,std::int16_t(bottom[1]),std::int16_t(bottom[0])}}};
}
inline ModelBoxVisibility classify_model_box(const ShortVector& low,const ShortVector& high,const ModelView& model,
        const std::array<ShortVector,4>& planes,int width=320,int height=240){
    unsigned all=0x3f,any=0,all_screen=0x1e;
    for(unsigned corner=0;corner<8;++corner){
        ShortVector point{};for(unsigned axis=0;axis<3;++axis)point[axis]=(corner&(1u<<axis))?high[axis]:low[axis];
        LongVector raw{};
        for(unsigned row=0;row<3;++row){
            std::int64_t sum=std::int64_t(model.translation[row])*4096;
            for(unsigned col=0;col<3;++col)sum+=std::int64_t(model.rotation[row*3+col])*point[col];
            raw[row]=int((row==1?-sum:sum)>>12);
        }
        int x=std::clamp(raw[0],-32768,32767),y=std::clamp(raw[1],-32768,32767),z=std::clamp(raw[2],-32768,32767);
        unsigned flags=z<model.near_z?1u:0u;
        for(unsigned plane=0;plane<4;++plane){const auto& p=planes[plane];
            if(std::int64_t(p[0])*x-std::int64_t(p[1])*y+std::int64_t(p[2])*z<0)flags|=2u<<plane;
        }
        auto projected=project_sky_vertex(raw[0],raw[1],raw[2],model.focal,model.center_x,model.center_y);
        unsigned screen=0;
        if(projected.error)flags|=32;
        else{int sx=static_cast<short>(projected.xy),sy=static_cast<short>(projected.xy>>16);
            screen=(sx<0?2u:0u)|(sx>=width?4u:0u)|(sy<0?8u:0u)|(sy>=height?16u:0u);}
        all&=flags;any|=flags;all_screen&=screen;
    }
    if((all|all_screen)&31)return ModelBoxVisibility::Outside;
    return any?ModelBoxVisibility::Clipped:ModelBoxVisibility::Inside;
}
}
