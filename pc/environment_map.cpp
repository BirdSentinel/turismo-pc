#include "environment_map.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
CarModelLod environment_geometry(const CarModelLod& source,const ModelView& view,unsigned level,unsigned page,unsigned clut,int origin_x,int origin_y) {
    if(level>64 || page>511 || clut>65535)throw std::invalid_argument("Environment material");
    auto result=source;result.primitives.clear();
    auto matrix=view.rotation;
    for(auto& coefficient:matrix)coefficient>>=6;
    if(!view.flip_cull)for(unsigned col=0;col<3;++col)matrix[3+col]=-matrix[3+col];
    for(const auto& base:source.primitives) {
        if((base.words[0]&0x10000000u) && level) {
            unsigned indices[]={(base.words[1]>>9)&1023,(base.words[1]>>19)&1023,base.words[2]&1023,(base.words[2]>>10)&1023};
            unsigned texcoords[4]{};
            for(unsigned i=0;i<base.vertex_count;++i) {
                if(indices[i]>=source.normals.size())throw std::runtime_error("Environment normal outside model");
                auto n=source.normals[indices[i]];
                unsigned components[2]{};
                for(unsigned row=0;row<2;++row) {
                    std::int64_t dot=std::int64_t(matrix[row*3])*n.x+std::int64_t(matrix[row*3+1])*n.y+std::int64_t(matrix[row*3+2])*n.z;
                    // Original GTE_ENV uses the background color registers as
                    // a caller-selected affine offset, then stores the low UV bytes.
                    auto value=std::clamp<std::int64_t>((dot>>12)+(row?origin_y:origin_x),-32768,32767);
                    components[row]=static_cast<unsigned>(value)&255;
                }
                texcoords[i]=components[0]|(components[1]<<8);
            }
            auto overlay=base;overlay.group=base.vertex_count==4?5:4;overlay.word_count=7;
            overlay.words[0]&=~0x10000000u;
            overlay.words[3]=0x26000000u|level|(level<<8)|(level<<16);
            overlay.words[4]=texcoords[0];overlay.words[5]=texcoords[1];
            overlay.words[6]=texcoords[2]|(texcoords[3]<<16);
            overlay.texture_override=true;overlay.texture_page=page;overlay.texture_clut=clut;
            overlay.direct_environment=true;
            // Ordering tables prepend: inserting the overlay first makes it
            // execute after its base surface, before nearer surfaces.
            result.primitives.push_back(overlay);
        }
        result.primitives.push_back(base);
    }
    return result;
}
}
