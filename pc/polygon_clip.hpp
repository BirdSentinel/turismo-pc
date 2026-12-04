#pragma once
#include "sky_projection.hpp"
namespace turismo {
// clip_poly_* obtains its edge weight with RTPS (H=inside distance,
// R33=inside-outside, VZ=4096), then shifts MAC0 by four. R33 and the
// saved distances are signed shorts; retain those narrowing operations.
inline int polygon_clip_weight(int inside,int outside) {
    auto h=static_cast<std::uint16_t>(inside);
    int depth=static_cast<std::int16_t>(inside-outside);
    return int(sky_projection_ratio(h,unsigned(std::max(depth,0)))>>4);
}
// MVMVA's two endpoint columns use (4096-weight,weight), SF=1 and LM=0.
// This also applies to the texture-coordinate matrix; unlike the previous
// floating-point interpolation, the result rounds down before IR saturation.
inline int polygon_clip_mix(int inside,int outside,int weight) {
    return int(std::clamp<std::int64_t>((std::int64_t(inside)*(4096-weight)+
        std::int64_t(outside)*weight)>>12,-32768,32767));
}
inline int polygon_clip_color(int inside,int outside,int focal,int depth) {
    // clip_poly_g/gt load the edge weight into IR0, but the subsequent
    // intersection RTPS replaces it (DQA=1,DQB=0) before DPCS. RGB comes
    // from the outside endpoint; FC is the inside endpoint shifted by 4.
    // Preserve that original staging rather than reusing the edge weight.
    const int cue=int(sky_projection_ratio(std::uint16_t(focal),
        unsigned(std::clamp(depth,0,65535)))>>12);
    return std::clamp((outside*4096+(inside-outside)*cue)>>12,0,255);
}
}
