#include "showroom.hpp"
#include "environment_map.hpp"
#include "model_transform.hpp"
#include "model_bounds.hpp"
#include <algorithm>
#include <cmath>
namespace turismo {
namespace {
unsigned environment_level(const CarModel& car,const ShowroomOptions& options,bool mirror) {
    auto camera=rotate_long(rotation_yxz(options.yaw+2048,options.pitch,0),{0,0xcccc,-0xc0000});
    int height=(car.front_radius-car.wheel_positions[0].y)*16;
    int distance[]={std::abs(camera[0]),std::abs((mirror?-height:height)-camera[1]),std::abs(camera[2])};
    std::sort(std::begin(distance),std::end(distance),std::greater<int>());
    int approx=(distance[0]+(distance[1]>>1)+(distance[2]>>2))>>8;
    std::int64_t scale=(std::int64_t(options.focal)*8192)/options.viewport_width;
    int denom=static_cast<int>((((scale*scale)>>12)*16)>>8)*10;
    if(denom<=0)return 0;
    int q=(approx*4096)/denom;
    auto level=(std::int64_t(80-((q*80)>>12))*std::max(0,4096-options.environment_fade))>>12;
    return unsigned(std::clamp<std::int64_t>(level,0,64));
}
}
std::array<std::uint32_t,66> showroom_floor_points(const ShowroomOptions& options){
    if(options.focal<=0 || options.floor_scale<0 || options.floor_scale>4096)throw std::invalid_argument("Invalid showroom floor projection");
    auto camera=rotation_yxz(0,options.pitch,0),inverse=matrix_transpose(camera);
    auto position=rotate_long(camera,{0,0xcccc,-0xc0000});LongVector relative{};unsigned extent=0;
    for(unsigned i=0;i<3;++i){relative[i]=-position[i];extent|=unsigned(std::abs(relative[i]));}
    int bits=-1;for(auto value=extent;value;value>>=1)++bits;bits=std::max(bits,18);
    const int vertex_shift=bits-18,position_shift=std::max(bits-12,0);
    ShortVector reduced{};for(unsigned i=0;i<3;++i)reduced[i]=static_cast<std::int16_t>(relative[i]>>position_shift);
    LongVector translation{};
    for(unsigned row=0;row<3;++row){std::int64_t dot=0;for(unsigned col=0;col<3;++col)dot+=int(inverse[row*3+col])*int(reduced[col]);
        // The floor reads MAC1..3, rather than saturated IR1..3.
        translation[row]=int((row==1?-dot:dot)>>12);
    }
    auto project=[&](int x,int z){LongVector point{};
        for(unsigned row=0;row<3;++row){std::int64_t dot=std::int64_t(inverse[row*3])*x+std::int64_t(inverse[row*3+2])*z;
            point[row]=translation[row]+int((row==1?-dot:dot)>>12);
        }
        // These are direct RTPS packets. The original does not clip the
        // ring geometrically or discard vertices when projection flags fire.
        return project_sky_vertex(point[0],point[1],point[2],options.focal,options.center_x,options.center_y).xy;
    };
    std::array<std::uint32_t,66> points{};points[0]=project(0,0);
    for(unsigned i=0;i<=64;++i){int x=fixed_sin(i*64)>>vertex_shift,z=fixed_cos(i*64)>>vertex_shift;
        // GTMENU primes two unscaled vertices before its loop. Its 2867
        // radius multiplier applies only to subsequently loaded vertices.
        if(i>=2){x=(x*options.floor_scale)>>12;z=(z*options.floor_scale)>>12;}
        points[i+1]=project(x,z);
    }
    return points;
}
ModelDrawStats draw_showroom_floor(PrimitiveRenderer& renderer,const ShowroomOptions& options){
    auto points=showroom_floor_points(options);const std::uint32_t additive=0xe1000220;renderer.submit({&additive,1});
    // All 64 G3 packets prepend to one OT slot, so submission is reversed.
    for(unsigned i=64;i>0;--i){const std::uint32_t packet[]={0x32404040,points[0],0,points[i],0,points[i+1]};renderer.submit(packet);}
    ModelDrawStats stats;stats.primitives=stats.triangles=64;return stats;
}
static ModelView showroom_mesh_view(const CarModel& car,const ShowroomOptions& options,bool reflected,bool shadow){
    auto camera=rotation_yxz(options.yaw+2048,options.pitch,0);
    auto position=rotate_long(camera,{0,0xcccc,-0xc0000});
    int height=shadow?0:(car.front_radius-car.wheel_positions[0].y)*16;
    LongVector relative={-position[0],(reflected?-height:height)-position[1],-position[2]};
    auto object=identity_rotation;if(reflected)object[4]=-4096;
    const auto& mesh=shadow?car.shadow:car.lods.at(0);
    auto view=normalized_model_view(matrix_transpose(camera),object,relative,mesh.shift,shadow?0:1);
    view.center_x=options.center_x;view.center_y=options.center_y;view.focal=options.focal;view.near_z=options.focal/2+1;
    view.texture_page=options.texture_page;view.clut=options.clut;view.flip_cull=reflected;
    view.subdivision_width=options.viewport_width;view.subdivision_height=options.viewport_height;
    auto frustum=view;frustum.center_x-=options.viewport_x;frustum.center_y-=options.viewport_y;
    view.clip_planes=model_clip_planes(frustum,options.frustum_margin,options.frustum_margin);
    return view;
}
ModelView showroom_body_view(const CarModel& car,const ShowroomOptions& options,bool reflected){
    return showroom_mesh_view(car,options,reflected,false);
}
ModelView showroom_shadow_view(const CarModel& car,const ShowroomOptions& options){
    return showroom_mesh_view(car,options,false,true);
}
ShowroomStats draw_showroom(PrimitiveRenderer& renderer,const CarModel& car,const ShowroomOptions& options) {
    auto model=car.lods.at(0);
    auto view=showroom_body_view(car,options);
    auto append_mesh=[&](ModelDrawQueue& queue,const CarModelLod& mesh,ModelView transform,bool shadow=false){
        auto visibility=classify_model_box({mesh.bbox_min.x,mesh.bbox_min.y,mesh.bbox_min.z},
            {mesh.bbox_max.x,mesh.bbox_max.y,mesh.bbox_max.z},transform,transform.clip_planes,transform.subdivision_width,transform.subdivision_height);
        if(visibility==ModelBoxVisibility::Outside)return ModelDrawStats{};
        if(visibility==ModelBoxVisibility::Inside){transform.clip_planes={};transform.model_subdivision=!shadow;}
        else if(!shadow)transform.clipped_texture_subdivision=ClippedTextureSubdivision::Body;
        return queue.append(mesh,transform);
    };
    auto reflection_view=[&](ModelView transform){
        transform.rotation=matrix_transpose(rotation_yxz(options.yaw+2048,options.pitch,0));
        if(transform.flip_cull)for(unsigned row=0;row<3;++row)transform.rotation[row*3+1]=-transform.rotation[row*3+1];
        return transform;
    };
    ShowroomStats stats;
    auto append_wheels=[&](ModelDrawQueue& queue,bool mirror,ModelDrawStats& total){
        auto camera_rotation=rotation_yxz(options.yaw+2048,options.pitch,0);
        auto camera=matrix_transpose(camera_rotation);
        auto position=rotate_long(camera_rotation,{0,0xcccc,-0xc0000});
        int height=(car.front_radius-car.wheel_positions[0].y)*16;
        auto mesh=wheel_geometry(0);
        for(unsigned i=0;i<4;++i){
            int width=(i&2)?car.rear_width:car.front_width,radius=(i&2)?car.rear_radius:car.front_radius;
            if(width<=0 || radius<=0)throw std::invalid_argument("Invalid showroom wheel dimensions");
            auto rotation=rotation_yxz((i&1)?-1024:1024,0,0);
            int aspect=width*4096/radius;
            for(unsigned row=0;row<3;++row)rotation[row*3+2]=static_cast<short>(std::clamp((int(rotation[row*3+2])*aspect)>>12,-32768,32767));
            auto wp=car.wheel_positions[i];int px=wp.x+((i&1)?(-width)>>1:width>>1);
            LongVector world{px*16,height+wp.y*16,wp.z*16};
            if(mirror){world[1]=-world[1];for(unsigned col=0;col<3;++col)rotation[3+col]=-rotation[3+col];}
            LongVector relative{};for(unsigned axis=0;axis<3;++axis)relative[axis]=world[axis]-position[axis];
            auto wheel=wheel_camera_view(camera,rotation,relative,radius);
            wheel.ordering_bucket_size=32;
            wheel.focal=options.focal;wheel.center_x=options.center_x;wheel.center_y=options.center_y;
            wheel.texture_page=options.texture_page;wheel.clut=options.clut;wheel.flip_cull=mirror;
            auto drawn=queue.append(mesh,wheel);
            total.primitives+=drawn.primitives;total.triangles+=drawn.triangles;total.near_clipped+=drawn.near_clipped;total.culled+=drawn.culled;
        }
    };
    if(options.clear) {
        static const std::array<std::uint16_t,320*240> black{};
        renderer.upload(0,0,320,240,black);
    }
    if(options.reflection) {
        auto mirror=showroom_body_view(car,options,true);
        auto reflected=options.environment?environment_geometry(model,reflection_view(mirror),environment_level(car,options,true),options.environment_page,options.environment_clut):model;
        ModelDrawQueue queue;stats.reflection=append_mesh(queue,reflected,mirror);
        append_wheels(queue,true,stats.reflection);queue.draw(renderer);
    }
    if(options.floor) {
        stats.floor=draw_showroom_floor(renderer,options);
    }
    if(options.environment)model=environment_geometry(model,reflection_view(view),environment_level(car,options,false),options.environment_page,options.environment_clut);
    ModelDrawQueue queue;stats.car=append_mesh(queue,model,view);
    append_wheels(queue,false,stats.car);
    auto shadow_stats=append_mesh(queue,car.shadow,showroom_shadow_view(car,options),true);
    stats.car.primitives+=shadow_stats.primitives;stats.car.triangles+=shadow_stats.triangles;
    stats.car.near_clipped+=shadow_stats.near_clipped;stats.car.culled+=shadow_stats.culled;
    queue.draw(renderer);
    return stats;
}
}
