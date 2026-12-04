#include "course_surface.hpp"
#include <stdexcept>
namespace turismo {
namespace {
std::uint32_t word(const Bytes& b,std::size_t p){return std::uint32_t(b.at(p))|(std::uint32_t(b.at(p+1))<<8)|(std::uint32_t(b.at(p+2))<<16)|(std::uint32_t(b.at(p+3))<<24);}
int half(const Bytes& b,std::size_t p){return std::int16_t(unsigned(b.at(p))|(unsigned(b.at(p+1))<<8));}
std::int32_t origin(const RaceCourseAssets& a,unsigned s,unsigned axis){return std::int32_t(word(a.geometry,a.blocks.at(s).header+48+axis*4)&0xfff00000u);}
std::int64_t side(const RaceCourseAssets& a,unsigned s,const CoursePosition& p){
    auto h=a.blocks.at(s).header;std::int64_t r=0;
    for(unsigned j=0;j<3;++j)r+=(std::int64_t(p[j])-std::int32_t(word(a.geometry,h+24+j*4)))*half(a.geometry,h+36+j*2);
    return r>>12;
}
using Vertex=std::array<int,3>; // Original surface storage: x, z, y.
Vertex vertex(const RaceCourseAssets& a,unsigned s,unsigned index){
    auto& m=a.blocks.at(s).meshes[0];if(index>=m.vertex_count)throw std::runtime_error("Invalid surface vertex");
    auto p=m.vertices+index*8;return {half(a.geometry,p),half(a.geometry,p+2),half(a.geometry,p+4)};
}
std::array<Vertex,4> vertices(const RaceCourseAssets& a,unsigned s,std::size_t p){
    auto w=word(a.geometry,p),v=word(a.geometry,p+4);
    auto c=vertex(a,s,(w>>18)&511);
    return {vertex(a,s,w&511),vertex(a,s,(w>>9)&511),c,(w&0x40000000)?vertex(a,s,v&511):c};
}
}
unsigned update_course_sector(const RaceCourseAssets& a,unsigned sector,const CoursePosition& p){
    if(sector>=a.blocks.size())throw std::out_of_range("Course sector");
    // Bound traversal on malformed or spatially ambiguous circular tracks.
    for(std::size_t n=0;n<a.blocks.size();++n){
        if(side(a,sector,p)>=0)break;
        auto prev=a.blocks[sector].previous;if(prev==65535)return sector;sector=prev;
    }
    for(std::size_t n=0;n<a.blocks.size();++n){
        auto next=a.blocks[sector].next;if(next==65535 || side(a,next,p)<0)return sector;sector=next;
    }
    return sector;
}
unsigned find_course_sector(const RaceCourseAssets& a,const CoursePosition& p){
    if(a.blocks.empty())throw std::runtime_error("Empty course");
    unsigned best=0;auto distance=std::numeric_limits<std::int64_t>::max();
    for(unsigned i=0;i<a.blocks.size();++i){std::int64_t d=0;
        for(unsigned j=0;j<3;++j){auto delta=(std::int64_t(std::int32_t(word(a.geometry,a.blocks[i].header+48+j*4)))-p[j])>>16;d+=delta*delta;}
        if(d<distance){distance=d;best=i;}
    }
    return update_course_sector(a,best,p);
}
std::optional<std::size_t> find_surface_polygon(const RaceCourseAssets& a,unsigned s,const CoursePosition& p){
    auto& block=a.blocks.at(s);auto grid=block.surface_grid;
    auto x=(std::int64_t(p[0])-origin(a,s,0))>>8,z=(std::int64_t(p[2])-origin(a,s,2))>>8;
    auto cx=(x-half(a.geometry,grid))>>half(a.geometry,grid+4),cz=(z-half(a.geometry,grid+2))>>half(a.geometry,grid+6);
    if(cx<0 || cx>=4 || cz<0 || cz>=4)return {};
    x=std::int16_t(x);z=std::int16_t(z);
    for(auto polygon:block.surfaces[cz*4+cx]){
        auto v=vertices(a,s,polygon);unsigned count=(word(a.geometry,polygon)&0x40000000)?4:3;bool inside=true;
        for(unsigned j=0;j<count;++j){auto& u=v[j];auto& w=v[(j+1)%count];
            if((u[0]-x)*(w[1]-z)-(u[1]-z)*(w[0]-x)<0){inside=false;break;}}
        if(inside)return polygon;
    }
    return {};
}
int course_distance(const RaceCourseAssets& a,unsigned sector,const CoursePosition& p){
    sector=update_course_sector(a,sector,p);auto next=a.blocks.at(sector).next;
    auto h=a.blocks[sector].header;int distance=std::int32_t(word(a.geometry,h+16));
    if(next==65535)return distance;
    auto nh=a.blocks.at(next).header;
    auto from=(side(a,sector,p)*half(a.geometry,h+22))>>12;
    std::int64_t next_dot=0;
    for(unsigned j=0;j<3;++j)next_dot+=(std::int64_t(std::int32_t(word(a.geometry,nh+24+j*4)))-p[j])*half(a.geometry,nh+36+j*2);
    auto to=((next_dot>>12)*half(a.geometry,h+20))>>12;
    auto total=from+to;auto fraction=total?from*4096/total:0;
    std::int64_t result=std::int32_t(word(a.geometry,nh+16))-distance;
    if(result>a.lap_length)result-=a.lap_length;else if(result<0)result+=a.lap_length;
    result=(result*fraction)>>12;result+=distance;
    if(result>a.lap_length)result-=a.lap_length;else if(result<0)result+=a.lap_length;
    return static_cast<int>(result);
}
std::int32_t interpolate_surface_height(const RaceCourseAssets& a,unsigned s,std::size_t polygon,const CoursePosition& p){
    auto v=vertices(a,s,polygon);Vertex u=v[0],w=v[1],c=v[2];
    auto x=(std::int64_t(p[0])-origin(a,s,0))>>8,z=(std::int64_t(p[2])-origin(a,s,2))>>8;
    if(word(a.geometry,polygon)&0x40000000){
        for(unsigned j=0;j<3;++j)c[j]=(v[0][j]+v[1][j]+v[2][j]+v[3][j])/4;
        unsigned flags=0;for(unsigned j=0;j<4;++j)if((x-c[0])*(v[j][1]-c[1])-(z-c[1])*(v[j][0]-c[0])>0)flags|=1u<<j;
        unsigned first=0;
        switch(flags){case 1:case 3:case 7:first=3;break;case 4:case 12:case 13:first=1;break;case 8:case 9:case 11:first=2;break;}
        u=v[first];w=v[(first+1)%4];
    }
    std::int64_t ax=u[0]-c[0],az=u[1]-c[1],bx=w[0]-c[0],bz=w[1]-c[1];x-=c[0];z-=c[1];
    auto denominator=ax*bz-az*bx;
    auto numerator=(u[2]-c[2])*(bz*x-bx*z)+(w[2]-c[2])*(ax*z-az*x);
    return std::int32_t((denominator?numerator*256/denominator:0)+std::int64_t(c[2])*256+origin(a,s,1));
}
CourseSurface query_course_surface(const RaceCourseAssets& a,unsigned hint,const CoursePosition& p){
    CourseSurface result;result.sector=update_course_sector(a,hint,p);auto& b=a.blocks[result.sector];
    for(auto s:{result.sector,b.next,b.previous})if(s!=65535){
        auto polygon=find_surface_polygon(a,s,p);if(!polygon)continue;
        result.polygon=polygon;auto flags=word(a.geometry,*polygon+4);
        result.attributes={static_cast<unsigned char>(flags>>28),static_cast<unsigned char>((flags>>23)&3),static_cast<unsigned char>((flags>>25)&3)};
        result.height=interpolate_surface_height(a,s,*polygon,p);break;
    }
    return result;
}
}
