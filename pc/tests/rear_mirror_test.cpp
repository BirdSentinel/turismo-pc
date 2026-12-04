#include "rear_mirror.hpp"
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output directory");SystemData system(argv[1]);
    auto request=resolve_race(system,{});RaceCourseAssets course(argv[1],request.course_id);
    SkyAssets sky(argv[1],system.course_skies.at(request.course_id));
    CourseView view;view.position=course.grid_origin;view.position[1]+=0x10000;
    view.rotation=matrix_transpose(rotation_yxz(course.grid_angle,0,0));view.focal=214;view.center_y=104;
    PrimitiveRenderer renderer;course.upload_textures(renderer);sky.upload(renderer);
    ModelView sky_view;sky_view.rotation=view.rotation;sky_view.focal=view.focal;sky_view.center_y=view.center_y;
    draw_sky(renderer,sky,sky_view);draw_road(renderer,course,view);auto before=renderer;
    bool called=false;draw_rear_mirror(renderer,sky,course,view,[&](ModelDrawQueue&,const CourseView& mirror){
        called=true;check(mirror.mirrored && mirror.viewport_width==110 && !mirror.scene_objects,"Mirror world pass lost its rendering mode");});
    check(called,"Mirror omitted car pass");unsigned content=0,changed=0;
    for(int y=0;y<512;++y)for(int x=0;x<1024;++x){
        bool inside=x>=105 && x<215 && y>=14 && y<46;
        if(!inside)check(renderer.pixel(x,y)==before.pixel(x,y),"Mirror modified main view or texture memory outside rectangle");
        else {int u=x-105,v=y-14;
            if(u<2 || u>=108 || v<2 || v>=30)check(renderer.pixel(x,y)==0,"Original mirror frame is not black");
            else content+=renderer.pixel(x,y)!=0;
            changed+=renderer.pixel(x,y)!=before.pixel(x,y);
        }
    }
    check(content>100 && changed>100,"Mirror lacks rendered content");
    auto without_mesh=sky;without_mesh.models={};auto backdrop_only=before;
    draw_rear_mirror(backdrop_only,without_mesh,course,view);
    for(int y=14;y<46;++y)for(int x=105;x<215;++x)
        check(backdrop_only.pixel(x,y)==renderer.pixel(x,y),"Mirror drew a sky mesh absent from original mirror pass");
    auto synthetic=without_mesh;auto& mesh=synthetic.models[0];
    const auto mirror_camera=rear_mirror_view(view).camera;
    const auto inverse=matrix_transpose(mirror_camera.rotation);
    for(LongVector p:std::array<LongVector,4>{{{-200,200,100},{200,200,100},{-200,-200,100},{200,-200,100}}}){
        auto world=rotate_long(inverse,p);mesh.vertices.push_back({std::int16_t(world[0]),std::int16_t(world[1]),std::int16_t(world[2]),0});
    }
    ModelPrimitive quad;quad.group=1;quad.vertex_count=4;quad.vertices={0,1,3,2};quad.words[3]=0x28ff00ff;mesh.primitives={quad};
    ModelView sky_camera;sky_camera.rotation=mirror_camera.rotation;sky_camera.focal=55;sky_camera.center_x=55;sky_camera.center_y=16;
    PrimitiveRenderer full_sky,just_backdrop;draw_sky(full_sky,synthetic,sky_camera,110,32);
    draw_sky_backdrop(just_backdrop,synthetic,sky_camera,110,32);
    check(full_sky.read_display(0,0,110,32).pixels!=just_backdrop.read_display(0,0,110,32).pixels,"Synthetic mirror sky mesh is invisible");
    auto synthetic_mirror=before;draw_rear_mirror(synthetic_mirror,synthetic,course,view);
    for(int y=14;y<46;++y)for(int x=105;x<215;++x)
        check(synthetic_mirror.pixel(x,y)==renderer.pixel(x,y),"Mirror included synthetic sky geometry");
    // The local mirror environment must replace the inherited draw offset.
    auto shifted=before;
    const std::uint32_t draw_offset=0xe5000000u|200u|(100u<<11);
    shifted.submit({&draw_offset,1});
    draw_rear_mirror(shifted,sky,course,view);
    for(int y=14;y<46;++y)for(int x=105;x<215;++x)
        check(shifted.pixel(x,y)==renderer.pixel(x,y),"Mirror inherited main-view draw offset");
    Platform platform;platform.present(renderer.read_display(0,0,320,240));std::filesystem::create_directories(argv[2]);
    platform.save_frame(std::filesystem::path(argv[2])/"rear-mirror.bmp");
    RaceCars models(argv[1],system);auto car=models.load(request.car_id,system.course_car_banks.at(request.course_id));
    car.texture.upload_race_color(renderer,7,0x4014,0,system.course_car_lighting.at(request.course_id));
    RaceCarPose pose;pose.rotation=matrix_transpose(view.rotation);
    auto offset=rotate_long(pose.rotation,{0,-0xcccc,-0x40000});
    for(unsigned i=0;i<3;++i)pose.position[i]=view.position[i]+offset[i];
    auto empty=renderer;draw_rear_mirror(empty,sky,course,view);
    unsigned triangles=0;draw_rear_mirror(renderer,sky,course,view,[&](ModelDrawQueue& queue,const CourseView& mirror){
        triangles=append_race_car_body(queue,car.model,pose,mirror,0,{7,0x4014}).triangles;
    });
    unsigned car_pixels=0;for(int y=16;y<44;++y)for(int x=107;x<213;++x)car_pixels+=renderer.pixel(x,y)!=empty.pixel(x,y);
    check(triangles>0 && car_pixels>10,"Real rival model did not appear in reflected view");
    platform.present(renderer.read_display(0,0,320,240));platform.save_frame(std::filesystem::path(argv[2])/"rear-mirror-rival.bmp");
    std::cout<<"PASS: reflected course/sky, 110x32 clipping, two black outlines, car-pass routing and all outside pixels preserved\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
