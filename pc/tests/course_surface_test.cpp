#include "course_surface.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* message){if(!value)throw std::runtime_error(message);}
void put(Bytes& b,unsigned p,std::uint32_t v,unsigned n=4){for(unsigned i=0;i<n;++i)b.at(p+i)=static_cast<unsigned char>(v>>(8*i));}
int main(int argc,char** argv){try{
    if(argc<2)throw std::runtime_error("Expected data path");
    SystemData system(argv[1]);unsigned hits=0,polygons=0;
    for(unsigned i=0;i<system.course_codes.size();++i){
        RaceCourseAssets a(argv[1],i);unsigned course_hits=0;
        for(auto p:a.grid_positions){auto s=query_course_surface(a,find_course_sector(a,p),p);if(s.polygon)++course_hits;}
        // Check real polygon centers using the original block's quantized origin.
        for(unsigned s=0;s<a.blocks.size();++s){auto& b=a.blocks[s];
            auto read=[&](std::size_t p){std::uint32_t v=0;for(unsigned j=0;j<4;++j)v|=std::uint32_t(a.geometry.at(p+j))<<(8*j);return v;};
            for(auto& cell:b.surfaces)for(auto poly:cell){
                auto w=read(poly);unsigned count=(w&0x40000000)?4:3;
                unsigned ids[]={w&511,(w>>9)&511,(w>>18)&511,read(poly+4)&511};
                CoursePosition p{};
                for(unsigned j=0;j<count;++j)for(unsigned k=0;k<3;++k){auto off=b.meshes[0].vertices+ids[j]*8+(k==1?4:k==2?2:0);p[k]+=std::int16_t(read(off)&65535);}
                for(unsigned k=0;k<3;++k)p[k]=p[k]/int(count)*256+std::int32_t(read(b.header+48+k*4)&0xfff00000u);
                auto h=interpolate_surface_height(a,s,poly,p);check(h!=INT32_MAX,"Invalid real polygon height");++polygons;
            }
        }
        hits+=course_hits;
    }
    check(hits>0 && polygons>1000,"Real surface coverage");
    RaceCourseAssets a(argv[1],0);a.geometry.assign(512,0);a.blocks.resize(1);
    auto& b=a.blocks[0];b={};b.previous=b.next=65535;b.surface_grid=164;b.meshes[0].vertices=280;b.meshes[0].vertex_count=4;
    put(a.geometry,168,8,2);put(a.geometry,170,8,2);
    for(auto& cell:b.surfaces)cell={320};
    const int xyz[4][3]={{0,0,0},{100,0,100},{100,100,200},{0,100,100}};
    for(unsigned j=0;j<4;++j)for(unsigned k=0;k<3;++k)put(a.geometry,280+j*8+k*2,xyz[j][k],2);
    put(a.geometry,320,0x40000000u|(1<<9)|(2<<18));put(a.geometry,324,3|(5u<<28)|(2u<<23)|(1u<<25));
    for(int z=0;z<=100;z+=10)for(int x=0;x<=100;x+=10){CoursePosition p{x*256,999,z*256};auto q=query_course_surface(a,0,p);
        check(q.polygon==320,"Quad containment");check(q.height==(x+z)*256,"Sloped quad interpolation");check(q.attributes==std::array<unsigned char,3>{5,2,1},"Surface attributes");}
    auto outside=query_course_surface(a,0,{101*256,0,50*256});check(!outside.polygon && outside.height==INT32_MAX && outside.attributes[0]==7 && outside.attributes[1]==4,"Off-track sentinel");
    // A non-planar quad is split around the mean center, not a diagonal.
    for(unsigned j=0;j<4;++j)put(a.geometry,280+j*8+4,j==2?100:0,2);
    check(query_course_surface(a,0,{50*256,0,50*256}).height==25*256,"Non-planar quad center");
    check(query_course_surface(a,0,{50*256,0,0}).height==0,"Non-planar quad front edge");
    check(query_course_surface(a,0,{100*256,0,50*256}).height==50*256,"Non-planar quad right edge");
    check(query_course_surface(a,0,{50*256,0,100*256}).height==50*256,"Non-planar quad back edge");
    check(query_course_surface(a,0,{0,0,50*256}).height==0,"Non-planar quad left edge");
    for(unsigned j=0;j<4;++j)put(a.geometry,280+j*8+4,xyz[j][2],2);
    put(a.geometry,320,(1<<9)|(2<<18));
    check(query_course_surface(a,0,{75*256,0,25*256}).height==100*256,"Triangle interpolation");
    check(!query_course_surface(a,0,{25*256,0,75*256}).polygon,"Triangle outside");
    // Translation by the masked block origin must preserve local interpolation.
    put(a.geometry,48,0x200123);put(a.geometry,52,0xfff00123);put(a.geometry,56,0x300123);
    check(query_course_surface(a,0,{0x200000+75*256,0,0x300000+25*256}).height==-0x100000+100*256,"Quantized world origin");
    a.geometry.assign(1024,0);a.blocks.resize(3);
    for(unsigned j=0;j<3;++j){auto& block=a.blocks[j];block.header=j*164;block.previous=j?j-1:65535;block.next=j<2?j+1:65535;
        put(a.geometry,j*164+24,j*65536);put(a.geometry,j*164+36,4096,2);put(a.geometry,j*164+48,j*65536+32768);}
    check(update_course_sector(a,0,{98304,0,0})==1,"Forward sector crossing");
    check(update_course_sector(a,2,{32768,0,0})==0,"Backward sector crossing");
    check(update_course_sector(a,0,{65536,0,0})==1,"Sector boundary inclusion");
    check(update_course_sector(a,2,{262144,0,0})==2,"Open track end");
    check(find_course_sector(a,{98304,0,0})==1,"Nearest sector refinement");
    a.lap_length=1000;
    for(unsigned j=0;j<3;++j){put(a.geometry,j*164+16,j*100);put(a.geometry,j*164+20,4096,2);put(a.geometry,j*164+22,4096,2);}
    check(course_distance(a,0,{16384,0,0})==25,"Quarter-sector lap distance");
    check(course_distance(a,0,{65536,0,0})==100,"Lap distance at sector crossing");
    check(course_distance(a,0,{98304,0,0})==150,"Lap distance refines sector");
    put(a.geometry,164+16,900);put(a.geometry,328+16,100);
    check(course_distance(a,1,{114688,0,0})==50,"Lap distance wraps finish line");
    std::cout<<"PASS: surface interpolation, boundaries, attributes, origin; "<<polygons<<" real references and "<<hits<<" grid hits across all courses\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
