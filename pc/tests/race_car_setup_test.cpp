#include "race_car_setup.hpp"
#include "course_surface.hpp"
#include "sky.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc>=2,"Need data path");const std::filesystem::path data(argv[1]);
    SystemData system(data);CarDatabase db(data);ArcadeCars models(data);unsigned placements=0;
    for(unsigned course_index=0;course_index<8;++course_index){
        ArcadeRaceSelection selection{};selection.course=course_index;
        auto request=resolve_race(system,selection);RaceCourseAssets course(data,request.course_id);
        auto asset=models.load(0,0);auto spec=load_race_car_specification(db,request);
        for(unsigned grid=0;grid<6;++grid){
            CarSlot slot{};place_race_car(slot,course,asset.model,spec.specification,grid,1,0,60);
            auto& car=slot.phys;
            check((slot.flags&1)!=0,"Placed entrant must be active");
            check(car.course_sector<course.blocks.size() && car.gear==1 && car.cfg.transmission==1,"Placed car state");
            check(car.dt==1092 && car.inv_dt==60*4096 && car.vel[0]==0 && car.vel[1]==0 && car.vel[2]==0,"Stationary 60 Hz setup");
            check(car.course_dist>=0 && car.course_dist<=course.lap_length,"Grid lap distance");
            check(car.edge_side==1 && car.edge[0][0].x==car.edge[1][0].x,"Original footprint initialized");
            for(auto& wheel:car.w)check(wheel.grounded==1 && wheel.grip==4096 && wheel.force_total>0,"Wheel rest load/contact");
            RaceCarPose pose{};update_race_car_pose(pose,slot,asset.model);
            check(pose.position[1]!=0 && pose.position[0]!=0,"Grid render pose");++placements;
            if(argc>2 && course_index==0 && grid==5){
                PrimitiveRenderer renderer;SkyAssets sky(data,system.course_skies[request.course_id]);
                sky.upload(renderer);course.upload_textures(renderer);asset.texture.upload_race_color(renderer,7,0x4014,0,system.course_car_lighting.at(request.course_id));
                const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
                CourseView view;view.position=pose.position;
                auto offset=rotate_long(pose.rotation,{0,0x30000,-0x90000});
                for(unsigned j=0;j<3;++j)view.position[j]+=offset[j];
                view.rotation=matrix_transpose(matrix_multiply(pose.rotation,rotation_yxz(0,-128,0)));
                ModelView sky_view;sky_view.rotation=view.rotation;sky_view.focal=view.focal;draw_sky(renderer,sky,sky_view);
                ModelDrawQueue queue;append_road(queue,course,view);
                check(append_race_car_body(queue,asset.model,pose,view).triangles>0,"Grid car body rendered");
                check(append_race_car_wheels(queue,car,pose,view).triangles>0,"Grid car wheels rendered");queue.draw(renderer);
                Platform platform;platform.present(renderer.read_display(0,0,320,240));
                std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"grid-car.bmp");
            }
        }
    }
    ArcadeRaceSelection selection{};auto request=resolve_race(system,selection);RaceCourseAssets course(data,request.course_id);
    for(int maker=0;maker<10;++maker)for(int model=0;model<(maker==4?2:maker>=8?3:4);++model){
        selection.maker=maker;selection.model=model;selection.handling=1;selection.gear=0;
        auto req=resolve_race(system,selection);auto asset=models.load(maker,model);auto spec=load_race_car_specification(db,req);
        CarSlot slot{};place_race_car(slot,course,asset.model,spec.specification,5,0,1);
        check(slot.phys.cfg.physics_mode==1 && slot.phys.cfg.transmission==0,"Selected handling/transmission");++placements;
        check(slot.phys.dt==2184 && slot.phys.inv_dt==30*4096 && slot.phys.f6ac,"Normal race timing and driving aids");
    }
    std::cout<<"PASS: "<<placements<<" original grid placements across eight Arcade courses and all selectable cars.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
