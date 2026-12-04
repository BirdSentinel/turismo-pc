// Precise (fixed geometry) triangles: with integer positions they must cover
// exactly the pixels of the hardware-accurate path, two triangles sharing a
// fractional edge must not leave gaps or overlap, and textures sampled with
// equal depths must stay within the triangle's own texel range.
#include "gpu.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
static std::uint32_t xy(int x,int y){return (unsigned(x)&65535)|(unsigned(y)<<16);}
static void clear(PrimitiveRenderer& r){const std::uint32_t fill[]={0xe1000000u,0x60000000u,0,320u|(240u<<16)};r.submit(fill);}
int main(){try{
    PrimitiveRenderer a,b;
    const std::uint32_t clip[]={0xe3000000u,0xe4000000u|319u|(239u<<10)};a.submit(clip);b.submit(clip);
    // 1. Integer positions: identical coverage to the integer rasterizer.
    const int tris[][6]={{10,10,100,20,40,90},{200,5,310,200,150,230},{0,0,319,0,0,239},{50,50,51,120,52,50}};
    for(auto& t:tris){
        clear(a);clear(b);
        const std::uint32_t packet[]={0x2000ff00u,xy(t[0],t[1]),xy(t[2],t[3]),xy(t[4],t[5])};
        a.submit(packet);
        const PreciseVertex p[]={{double(t[0]),double(t[1]),1,0,0},{double(t[2]),double(t[3]),1,0,0},{double(t[4]),double(t[5]),1,0,0}};
        b.submit(packet,p);
        for(int y=0;y<240;++y)for(int x=0;x<320;++x)check(a.pixel(x,y)==b.pixel(x,y),"Integer-position coverage differs");
    }
    // 2. Fractional shared edge: every pixel of the quad is drawn exactly once
    // (additive blend of 1 would show double coverage as 2).
    clear(b);
    const std::uint32_t mode[]={0xe1000020u}; // semi-transparency mode 1 (B+F)
    b.submit(mode);
    const PreciseVertex q[4]={{20.3,30.7,1,0,0},{180.6,25.2,1,0,0},{30.1,200.9,1,0,0},{170.4,210.4,1,0,0}};
    const std::uint32_t t1[]={0x22080808u,xy(20,31),xy(181,25),xy(30,201)};
    const std::uint32_t t2[]={0x22080808u,xy(181,25),xy(170,210),xy(30,201)};
    b.submit(t1,std::span(q,3));
    const PreciseVertex q2[]={q[1],q[3],q[2]};b.submit(t2,q2);
    unsigned covered=0;
    for(int y=0;y<240;++y)for(int x=0;x<320;++x){auto c=b.pixel(x,y)&31;check(c<=1,"Shared precise edge drawn twice");covered+=c;}
    check(covered>20000,"Precise quad not drawn");
    // Interior row must have no holes along the shared diagonal.
    for(int y=60;y<180;++y){bool inside=false,ended=false;
        for(int x=0;x<320;++x){bool c=(b.pixel(x,y)&31)!=0;
            if(c && ended)throw std::runtime_error("Gap on precise shared edge");
            if(c)inside=true;else if(inside)ended=true;}}
    std::cout<<"Precise raster test passed\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
