#include "gpu.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string_view>
using namespace turismo;
namespace {
unsigned xy(int x,int y){return (unsigned(x)&65535)|(unsigned(y)<<16);}
struct Capture {int dx,dy;std::string_view minor;};
// Measured SCPH-5501 pixels, 2026-09-28 gpuraster_safe/03LIN.txt:
// https://psx.wiki/tests/gpu-rasterization/
constexpr Capture captures[]={
 {8,0,"888888888"},{8,2,"889999aaa"},{8,4,"899aabbcc"},{8,6,"89aabcdde"},
 {8,8,"89abcdefg"},{6,8,"899abccde"},{4,8,"8899aabbc"},{2,8,"8889999aa"},
 {0,8,"888888888"},{-2,8,"887777666"},{-4,8,"877665544"},{-6,8,"876654332"},
 {-8,8,"gfedcba98"},{-8,6,"edccba998"},{-8,4,"cbbaa9988"},{-8,2,"aa9999888"},
 {-8,0,"888888888"},{-8,-2,"667777888"},{-8,-4,"455667788"},{-8,-6,"234456778"},
 {-8,-8,"012345678"},{-6,-8,"233456678"},{-4,-8,"445566778"},{-2,-8,"666777788"},
 {0,-8,"888888888"},{2,-8,"aa9999888"},{4,-8,"cbbaa9988"},{6,-8,"edccba998"},
 {8,-8,"876543210"},{8,-6,"876654332"},{8,-4,"877665544"},{8,-2,"887777666"},
 {5,2,"8899aa"},{5,3,"899aab"},{7,2,"889999aa"},{7,3,"8899aabb"},
 {3,1,"8899"},{1,3,"8899"},{2,5,"8899aa"},{3,5,"899aab"},
 {1,0,"88"},{0,1,"88"},{1,1,"89"},{0,0,"8"},
 {3,2,"899a"},{-3,2,"a998"},{3,-2,"8776"},{-3,-2,"6778"}};
}
int main(){try{
 unsigned cases=0;
 for(const auto& c:captures)for(bool reverse:{false,true})for(bool clipped:{false,true})for(int shift:{0,25}){
    PrimitiveRenderer gpu;
    std::uint32_t env[]={0xe1000020u,0xe5000000u|unsigned(shift)|(unsigned(shift)<<11),
        0xe3000000u|unsigned(shift+(clipped?5:0))|(unsigned(shift+(clipped?5:0))<<10),
        0xe4000000u|unsigned(shift+(clipped?12:16))|(unsigned(shift+(clipped?12:16))<<10)};
    gpu.submit(env);
    std::uint32_t packet[]={0x42000008u,xy(8,8),xy(8+c.dx,8+c.dy)};
    if(reverse)std::swap(packet[1],packet[2]);gpu.submit(packet);
    bool expected[17][17]{};
    bool major_x=std::abs(c.dx)>=std::abs(c.dy);
    int start=8+std::min(0,major_x?c.dx:c.dy);
    for(unsigned i=0;i<c.minor.size();++i){char digit=c.minor[i];int minor=digit<='9'?digit-'0':digit-'a'+10;
        int x=major_x?start+int(i):minor,y=major_x?minor:start+int(i);
        expected[y][x]=!clipped||(x>=5&&x<=12&&y>=5&&y<=12);
    }
    for(int y=0;y<17;++y)for(int x=0;x<17;++x)
        if(gpu.pixel(x+shift,y+shift)!=(expected[y][x]?1:0))
            throw std::runtime_error("Hardware line mismatch dx="+std::to_string(c.dx)+" dy="+std::to_string(c.dy)+" reverse="+std::to_string(reverse));
    ++cases;
 }
 std::cout<<"PASS: "<<cases<<" hardware line capture comparisons, both directions, translated and clipped; additive pixels drawn once\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
