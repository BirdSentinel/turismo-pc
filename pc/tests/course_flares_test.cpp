#include "course_renderer.hpp"
#include <iostream>
#include <stdexcept>
#include <limits>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned road=0,scene=0,lit_courses=0;
    unsigned min_radius=65535,max_radius=0;std::int64_t min_norm=std::numeric_limits<std::int64_t>::max(),max_norm=0;
    for(unsigned id=0;id<system.course_codes.size();++id){RaceCourseAssets course(argv[1],id);unsigned count=0;
        auto inspect=[&](const RaceCourseAssets::Mesh& mesh,bool is_road){
            auto flares=decode_course_flares(course,mesh,is_road);check(flares.size()==mesh.flare_count,"Missing flare records");
            (is_road?road:scene)+=unsigned(flares.size());count+=unsigned(flares.size());
            for(const auto& flare:flares){min_radius=std::min(min_radius,flare.radius);max_radius=std::max(max_radius,flare.radius);
                std::int64_t norm=0;for(auto v:flare.direction)norm+=std::int64_t(v)*v;
                min_norm=std::min(min_norm,norm);max_norm=std::max(max_norm,norm);
                check((flare.color&0xff000000u)==0,"Unexpected flare color command byte");
            }
        };
        for(const auto& block:course.blocks)for(const auto& mesh:block.meshes)inspect(mesh,true);
        for(const auto& mesh:course.scene_meshes)inspect(mesh,false);
        if(count){++lit_courses;std::cout<<system.course_codes[id]<<": "<<count<<" flares\n";}
    }
    RaceCourseAssets fixture(argv[1],0);fixture.geometry.assign(40,0);RaceCourseAssets::Mesh mesh;
    mesh.flare_count=2;
    auto put=[&](unsigned at,unsigned value){fixture.geometry[at]=value&255;fixture.geometry[at+1]=(value>>8)&255;};
    put(0,0xfffe);put(2,3);put(4,4);put(6,0xffff);put(8,4096);put(10,0xf000);put(12,2048);put(14,0xabcd);
    put(16,0x5634);put(18,0x12);put(20,99);
    auto a=decode_course_flares(fixture,mesh,true),b=decode_course_flares(fixture,mesh,false);
    check(a[0].position==ShortVector{-2,4,3} && b[0].position==ShortVector{-2,3,4},"Position axis convention");
    check(a[0].direction==ShortVector{4096,2048,-4096} && b[0].direction==ShortVector{4096,-4096,2048},"Direction axis convention");
    check(a[0].radius==65535 && a[0].color==0x125634 && a[1].position[0]==99,"Radius, color or record stride");
    fixture.geometry.pop_back();bool rejected=false;try{decode_course_flares(fixture,mesh,true);}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"Truncated flare accepted");mesh.flare_count=0;mesh.flares=fixture.geometry.size();
    check(decode_course_flares(fixture,mesh,true).empty(),"Empty tail rejected");
    check(road && scene && lit_courses,"Missing shipped flare coverage");
    CourseLightFlare facing;facing.position={3,5,1000};facing.direction={0,0,-4096};
    check(course_flare_facing(facing,{0,0,0},{3,5,1000},0)==4089,"Road facing integer distance rounding");
    facing.direction={2048,0,-2048};
    check(course_flare_facing(facing,{1,0,0},{3,5,1000},0)==2038,"Road facing separate signed MAC rounding");
    // Origin dot=1000, shifted to 500; point dot=-499: numerator=1248.
    check(course_flare_facing(facing,{2000,0,0},{3,5,1000},1)==4082,"Road facing shifted origin MAC");
    facing.direction={0,0,4096};
    check(course_flare_facing(facing,{0,0,0},{3,5,1000},0)==0,"Back-facing road light retained");
    facing.position={0,0,20000};facing.direction={0,0,-4096};
    // IR3 is saturated to 32767 before the sorted distance estimate. The
    // 5/4 estimate then requires one additional paired right shift.
    check(course_flare_facing(facing,{0,0,0},{0,0,40000},0)==2500,"Road facing IR3 saturation/normalization");
    check(scene_flare_radius(100,4096,0)==100 && scene_flare_radius(100,4096,1)==400 && scene_flare_radius(100,4096,2)==1600,"Object light shifts both GPF inputs");
    check(scene_flare_radius(100,4096,-1)==0 && scene_flare_radius(100,4096,4)==0,"Object light LHU/SLLV/IR narrowing changed");
    check(scene_flare_radius(32767,32767,0)==32767,"Object light GPF saturation");
    std::cout<<"PASS: "<<road<<" road and "<<scene<<" scene flares across "<<lit_courses<<" lit courses; radius "<<min_radius<<".."<<max_radius<<", direction norm squared "<<min_norm<<".."<<max_norm<<"\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
