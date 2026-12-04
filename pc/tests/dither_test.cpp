#include "gpu.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool v,const char* why){if(!v)throw std::runtime_error(why);}
unsigned xy(unsigned x,unsigned y){return x|(y<<16);}
unsigned grey(unsigned n){return n|(n<<8)|(n<<16);}
int main(){try{
    // Independent expected 5-bit levels for an input intensity of 128, in
    // framebuffer order. Exercise all phases, toggles, saturation and offsets.
    constexpr int offsets[16]={-4,0,-3,1,2,-2,3,-1,-3,1,-4,0,3,-1,2,-2};
    for(unsigned value=0;value<256;++value)for(bool enabled:{false,true})for(unsigned shift:{0u,3u}){
        PrimitiveRenderer gpu;std::uint32_t mode=0xe1000000u|(enabled?0x200:0),offset=0xe5000000u|shift|(shift<<11);
        gpu.submit({&mode,1});gpu.submit({&offset,1});
        std::uint32_t packet[]={0x38000000u|grey(value),xy(8,8),grey(value),xy(12,8),grey(value),xy(8,12),grey(value),xy(12,12)};gpu.submit(packet);
        for(unsigned y=8+shift;y<12+shift;++y)for(unsigned x=8+shift;x<12+shift;++x){int d=enabled?offsets[(y%4)*4+x%4]:0;
            unsigned n=std::clamp(int(value)+d,0,255)/8;check(gpu.pixel(x,y)==(n|(n<<5)|(n<<10)),"Gouraud dither phase/saturation/offset");}
    }
    PrimitiveRenderer gpu;std::uint32_t mode=0xe1000200;gpu.submit({&mode,1});
    std::uint32_t flat[]={0x28808080,xy(8,8),xy(12,8),xy(8,12),xy(12,12)};gpu.submit(flat);
    for(unsigned y=8;y<12;++y)for(unsigned x=8;x<12;++x)check(gpu.pixel(x,y)==0x4210,"Flat polygon incorrectly dithered");
    std::uint32_t sprite[]={0x60808080,xy(8,8),xy(4,4)};gpu.submit(sprite);
    for(unsigned y=8;y<12;++y)for(unsigned x=8;x<12;++x)check(gpu.pixel(x,y)==0x4210,"Rectangle incorrectly dithered");
    std::uint32_t line[]={0x40808080,xy(8,8),xy(11,8)};gpu.submit(line);
    check(gpu.pixel(8,8)==0x3def && gpu.pixel(9,8)==0x4210,"Monochrome line not dithered");
    const std::uint16_t texture=0xc210;gpu.upload(640,256,1,1,{&texture,1});
    for(unsigned raw:{0u,1u}){
        std::uint32_t textured[]={0x2c808080u|(raw<<24),xy(8,8),0,xy(12,8),0x011a0000,xy(8,12),0,xy(12,12),0};gpu.submit(textured);
        for(unsigned y=8;y<12;++y)for(unsigned x=8;x<12;++x){unsigned n=raw?16:(128+offsets[(y%4)*4+x%4])/8;
            check(gpu.pixel(x,y)==(0x8000|n|(n<<5)|(n<<10)),"Texture modulation/raw dither or STP preservation");}
    }
    // Exhaust the 5-bit texel / 8-bit shading combinations before quantization.
    for(unsigned texel=0;texel<32;++texel)for(unsigned shade=0;shade<256;++shade){
        std::uint16_t t=std::uint16_t(0x8000|texel|(texel<<5)|(texel<<10));gpu.upload(640,256,1,1,{&t,1});
        std::uint32_t packet[]={0x2c000000u|grey(shade),xy(8,8),0,xy(12,8),0x011a0000,xy(8,12),0,xy(12,12),0};gpu.submit(packet);
        for(unsigned y=8;y<12;++y)for(unsigned x=8;x<12;++x){int intensity=int(texel*shade)/16+offsets[(y%4)*4+x%4];unsigned n=std::clamp(intensity,0,255)/8;
            check(gpu.pixel(x,y)==(0x8000|n|(n<<5)|(n<<10)),"Texture modulation precision/saturation");}
    }
    // Quantization precedes additive blending; preserve previously enabled
    // dithering across a polygon's texture-page update above.
    mode=0xe1000220;gpu.submit({&mode,1});sprite[0]=0x60282828;gpu.submit(sprite);
    std::uint32_t blend[]={0x3a808080,xy(8,8),0x808080,xy(12,8),0x808080,xy(8,12),0x808080,xy(12,12)};gpu.submit(blend);
    check(gpu.pixel(8,8)==0x5294 && gpu.pixel(9,8)==0x56b5,"Dither/blend operation order");
    std::cout<<"PASS: all 256 intensities, 16 phases, offsets, saturation, mode toggle, primitive exclusions, texture/STP and blending\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
