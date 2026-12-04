#include "course_walls.hpp"
#include <stdexcept>
namespace turismo {
namespace {
int half(const Bytes& b,std::size_t p){return static_cast<std::int16_t>(unsigned(b.at(p))|(unsigned(b.at(p+1))<<8));}
int word(const Bytes& b,std::size_t p){return static_cast<std::int32_t>(unsigned(b.at(p))|(unsigned(b.at(p+1))<<8)|(unsigned(b.at(p+2))<<16)|(unsigned(b.at(p+3))<<24));}
int dot(int x,int z,int nx,int nz){return static_cast<std::int32_t>(std::int64_t(x)*nx+std::int64_t(z)*nz);}
int subtract(int a,int b){return static_cast<std::int32_t>(std::uint32_t(a)-std::uint32_t(b));}
}
void intersect_course_walls(const RaceCourseAssets& course,unsigned index,WallSweep& p){
    auto& block=course.blocks.at(index);auto& b=course.geometry;
    int bx=word(b,block.header+48)&~0xfffff,bz=word(b,block.header+56)&~0xfffff;
    int x0=subtract(p.from[0],bx)>>8,z0=subtract(p.from[1],bz)>>8;
    int x1=subtract(p.to[0],bx)>>8,z1=subtract(p.to[1],bz)>>8;
    if(x0 < -32767 || x0>32767 || x1 < -32767 || x1>32767 || z0 < -32767 || z0>32767 || z1 < -32767 || z1>32767)return;
    int dx=static_cast<std::int16_t>(x1-x0),neg_dz=static_cast<std::int16_t>(z0-z1);
    for(auto& wall:block.walls){
        auto v0=block.meshes[0].vertices+wall.from*8,v1=block.meshes[0].vertices+wall.to*8;
        int ax=half(b,v0),az=half(b,v0+2),ex=half(b,v1),ez=half(b,v1+2);
        int origin=dot(ax,az,wall.nx,wall.nz);
        int before=subtract(dot(x0,z0,wall.nx,wall.nz),origin),after=subtract(dot(x1,z1,wall.nx,wall.nz),origin);
        if((before^after)>=0)continue;
        int end=dot(x1,z1,neg_dz,dx);
        int side0=subtract(dot(ax,az,neg_dz,dx),end),side1=subtract(dot(ex,ez,neg_dz,dx),end);
        if((side0^side1)>=0)continue;
        int denominator=subtract(before,after);
        if(!denominator)continue;
        int t=static_cast<int>(std::int64_t(before)*4096/denominator);
        if(t<p.fraction){p.fraction=t;p.hit_nz=wall.nz;p.hit_nx=static_cast<std::int16_t>(-wall.nx);}
    }
}
void probe_course_walls(const RaceCourseAssets& course,unsigned sector,WallSweep& p){
    auto& block=course.blocks.at(sector);p.fraction=4096;p.hit_nz=p.hit_nx=0;
    intersect_course_walls(course,sector,p);
    if(block.next!=65535)intersect_course_walls(course,block.next,p);
    if(block.previous!=65535)intersect_course_walls(course,block.previous,p);
}
}
