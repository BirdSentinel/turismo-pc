#include "replay_camera.hpp"
#include "race_car_assets.hpp"
#include "course_surface.hpp"
#include "driver_camera.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <cmath>
extern "C" {
#include "libgte.h"
void rotation_from_matrix(SVECTOR*,MATRIX*);
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");
    unsigned billboard_cases=0,old_yaw_differences=0;
    auto verify_billboard_yaw=[&](const FixedMatrix& view){
        const auto basis=matrix_transpose(view);MATRIX original{};SVECTOR angles{};
        std::memcpy(original.m,basis.data(),sizeof(original.m));rotation_from_matrix(&angles,&original);
        int actual=course_billboard_yaw(view);
        check(actual==angles.vy,"Billboard yaw differs from original camera angle extraction");
        int previous=int(std::lround(std::atan2(-double(view[2]),double(view[0]))*4096/(2*std::acos(-1.0))));
        old_yaw_differences+=((actual-previous)&4095)!=0;++billboard_cases;
    };
    for(int angle=0;angle<4096;++angle){
        CourseView view;view.rotation=matrix_transpose(rotation_yxz(angle,(angle*17)&4095,(angle*31)&4095));
        verify_billboard_yaw(view.rotation);verify_billboard_yaw(rear_mirror_view(view).camera.rotation);
    }
    for(int pole:{-4096,4096}){auto basis=identity_rotation;basis[7]=short(pole);verify_billboard_yaw(matrix_transpose(basis));}
    check(camera_direction_rotation({0,0,100000})==identity_rotation,"Forward look rotation");
    auto right=camera_direction_rotation({100000,0,0});check(right[2]==4096 && right[6]==-4096,"Right look rotation");
    auto up=camera_direction_rotation({0,100000,0});check(up[5]==4096 && up[8]==0,"Vertical look rotation");
    check(camera_direction_rotation({0,0,0})==identity_rotation,"Zero direction rotation");
    for(int x=-7;x<=7;++x)for(int y=-7;y<=7;++y)for(int z=-7;z<=7;++z){
        if(!x && !y && !z)continue;LongVector direction{x*12345,y*23456,z*34567};auto rotation=camera_direction_rotation(direction);
        verify_billboard_yaw(matrix_transpose(rotation));
        double length=std::sqrt(double(direction[0])*direction[0]+double(direction[1])*direction[1]+double(direction[2])*direction[2]);
        for(unsigned i=0;i<3;++i)check(std::abs(rotation[i*3+2]/4096.0-direction[i]/length)<0.002,"Camera does not aim at target");
    }
    check(old_yaw_differences>0,"Billboard angle fixtures did not detect the former floating/matrix-axis mismatch");
    std::cout<<"Original billboard yaw: "<<billboard_cases<<" camera/mirror/pole/direction cases, "<<old_yaw_differences<<" corrected angles\n";
    SystemData system(argv[1]);RaceCars cars(argv[1],system);auto model=cars.load(system.car_index("tspnn"),0).model;
    check(model.lods[0].camera_size>0,"Original camera size missing");std::array<unsigned,4> types{};
    ReplayCamera camera;
    for(unsigned id=0;id<system.course_codes.size();++id){RaceCourseAssets course(argv[1],id);
        camera.update(course,course.grid_origin,{0,0,0},0,-1,0,model.lods[0],0);
        check(camera.event_type()==-1 && camera.view().sector==0,"Fallback camera lost tracked sector");
        for(const auto& item:course.camera_events){
            auto data=std::span(course.geometry).subspan(item.offset,item.end-item.offset);
            auto word=[&](unsigned at){return unsigned(data[at])|(unsigned(data[at+1])<<8);};
            auto integer=[&](unsigned at){unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(data[at+i])<<(i*8);return int(value);};
            int lap=word(2),distance=integer(8);auto event=find_course_camera(course,lap,distance);
            if(!event || event->offset!=item.offset)continue;
            // Deliberately use a tracked sector different from a fresh position lookup.
            unsigned car_sector=(find_course_sector(course,course.grid_origin)+1)%course.blocks.size();
            camera.update(course,course.grid_origin,{0,0,0},0,lap,distance,model.lods[0],car_sector);
            if(item.type==2)check(camera.view().sector==car_sector,"Car camera lost tracked sector");
            else check(camera.view().sector==update_course_sector(course,event->sector,camera.view().position),"Track camera sector");
            check(camera.event_type()==int(item.type),"Course camera selection");check(camera.view().focal>0,"Invalid camera projection");
            check(camera.view().center_x==160 && camera.view().center_y==104,"Original viewport center");
            if(item.type==1)check(camera.view().position==LongVector{integer(20),integer(24),integer(28)},"Fixed camera position");
            if(item.type==0)check(camera.view().focal==int(word(16)),"Path projection start");
            if(item.type==3){if(word(18)<=word(16))check(camera.view().focal>=int(word(18)) && camera.view().focal<=int(word(16)),"Zoom bounds");
                else check(camera.view().focal==int(word(16)) || camera.view().focal==int(word(18)),"Original reversed zoom bounds");}
            ++types[item.type];
        }
    }
    for(auto count:types)check(count>0,"Untested camera event type");
    std::cout<<"PASS: native replay cameras across all courses; path/fixed/preset/zoom counts "<<types[0]<<'/'<<types[1]<<'/'<<types[2]<<'/'<<types[3]<<"\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
