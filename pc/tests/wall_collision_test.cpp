#include "wall_collision.hpp"
#include <iostream>
#include <stdexcept>
extern "C" {void car_update_corners(CarPhys*);void car_copy_corners(CarPhys*);}
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void put(Bytes& b,unsigned p,int v,unsigned n=4){for(unsigned j=0;j<n;++j)b.at(p+j)=static_cast<unsigned char>(static_cast<unsigned>(v)>>(8*j));}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system(argv[1]);unsigned wall_count=0;
    for(unsigned i=0;i<system.course_codes.size();++i){RaceCourseAssets course(argv[1],i);for(auto& block:course.blocks)wall_count+=block.walls.size();}
    check(wall_count>1000,"Real wall coverage");
    RaceCourseAssets course(argv[1],0);course.geometry.assign(256,0);course.blocks.resize(1);
    auto& block=course.blocks[0];block={};block.previous=block.next=65535;block.meshes[0].vertices=164;block.meshes[0].vertex_count=2;
    block.walls={{0,1,-4096,0}};put(course.geometry,166,-1000,2);put(course.geometry,174,1000,2);
    WallSweep sweep{{-25600,0},{25600,0}};probe_course_walls(course,0,sweep);
    check(sweep.fraction==2048 && sweep.hit_nx==4096 && sweep.hit_nz==0,"Perpendicular crossing and wall normal");
    sweep={{25600,0},{-25600,0}};probe_course_walls(course,0,sweep);check(sweep.fraction==2048,"Reverse crossing");
    sweep={{-25600,256256},{25600,256256}};probe_course_walls(course,0,sweep);check(sweep.fraction==4096,"Beyond quantized endpoint does not intersect");
    sweep={{-25600,-10000},{-25600,10000}};probe_course_walls(course,0,sweep);check(sweep.fraction==4096,"Parallel movement");
    put(course.geometry,48,-1048576);sweep={{-1048576-25600,0},{-1048576+25600,0}};
    probe_course_walls(course,0,sweep);check(sweep.fraction==2048,"Negative quantized block origin");put(course.geometry,48,0);
    CarSlot slot{};auto& car=slot.phys;car.cfg.width=200;car.cfg.front_len=car.cfg.rear_len=300;
    car.pos[0]=-1000;car.dt=2184;car.vel[0]=60000;car.vel[1]=10000;car_update_corners(&car);car_copy_corners(&car);
    PhysicsDelta delta{2000,333,0,0};
    advance_course_collisions(course,std::span(&slot,1),std::span(&delta,1),true);
    check(car.pos[0]==-1000 && car.pos[1]==0,"Countdown does not move car");
    advance_course_collisions(course,std::span(&slot,1),std::span(&delta,1));
    check(car.track_hit && (car.collision_flags&1) && car.pos[0]<-100,"Original rewind stops body before wall");
    check(car.vel[0]==0 && car.vel[1]==10000 && car.pos[1]>0,"Original slide preserves tangential velocity");
    check(car.impact>0,"Original wall impact response");
    block.walls.clear();auto x=car.pos[0],z=car.pos[1];delta={100,200,30,5};
    advance_course_collisions(course,std::span(&slot,1),std::span(&delta,1));
    check(car.pos[0]==x+100 && car.pos[1]==z+200 && car.pos[2]==30 && car.yaw==5 && !car.track_hit,"Unobstructed movement");
    std::cout<<"PASS: "<<wall_count<<" real wall records, fixed-point crossing, original rewind/slide/impact and countdown.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
