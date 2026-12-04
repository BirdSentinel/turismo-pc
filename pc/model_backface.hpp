#pragma once
#include "fixed_math.hpp"
namespace turismo {
// model_draw_clipped's OP + split 12/12/8-bit MVMVA fallback. Subtractions
// enter signed 16-bit GTE operands; testing a floating camera-space normal
// loses both this wrapping and the original negative rounding at zero.
inline int model_backface_value(const ShortVector& a,const ShortVector& b,const ShortVector& c,const ShortVector& camera){
    ShortVector p{},q{},r{};
    for(unsigned i=0;i<3;++i){p[i]=static_cast<std::int16_t>(int(a[i])-camera[i]);
        q[i]=static_cast<std::int16_t>(int(b[i])-camera[i]);r[i]=static_cast<std::int16_t>(int(c[i])-camera[i]);}
    std::int64_t cross[]={std::int64_t(q[1])*r[2]-std::int64_t(q[2])*r[1],
        std::int64_t(q[2])*r[0]-std::int64_t(q[0])*r[2],std::int64_t(q[0])*r[1]-std::int64_t(q[1])*r[0]};
    return int((std::int64_t(p[0])*cross[0]+std::int64_t(p[1])*cross[1]+std::int64_t(p[2])*cross[2])>>24);
}
}
