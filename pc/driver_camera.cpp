#include "driver_camera.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
RearMirrorView rear_mirror_view(const CourseView& active){
    // rear_view_mirror_draw: base.mat * pitch(-32) * Z reflection,
    // followed by camera_build_view_rotation's transpose. Native views use
    // world Y-up, so the GTE screen-Y basis is applied by the renderer.
    constexpr FixedMatrix z_flip{4096,0,0,0,4096,0,0,0,-4096};
    const auto base=matrix_transpose(active.rotation);
    RearMirrorView result;auto& view=result.camera;
    view.rotation=matrix_transpose(matrix_multiply(base,matrix_multiply(rotation_yxz(0,-32,0),z_flip)));
    const auto offset=rotate_long(base,{0,0x3333,0x8000});
    for(unsigned i=0;i<3;++i)view.position[i]=active.position[i]+offset[i];
    view.focal=55;view.center_x=55;view.center_y=16;
    view.mirrored=true;view.viewport_width=110;
    view.viewport_height=32;view.margin_x=8;view.margin_y=8;
    view.sector=active.sector;
    // Original mirror draws course blocks, not the separate scene-object pass.
    view.scene_objects=false;view.light_flares=false;
    // PC draw-distance extension follows the main view (1 = original).
    if(active.draw_distance>1){
        view.draw_distance=active.draw_distance;view.ordering_bucket_limit=active.ordering_bucket_limit;
        view.lod_width=std::max(1,view.viewport_width/active.draw_distance);
    }
    return result;
}
void CarOrbitCamera::update(const LongVector& position){
    // Original camera_orbit_car: init_camera clears yaw, each display update
    // adds 16, then rotates (0, 0x10000, -0x58000) at pitch -64.
    yaw_=std::uint16_t(yaw_+16);
    auto rotation=rotation_yxz(static_cast<std::int16_t>(yaw_),-64,0);
    auto offset=rotate_long(rotation,{0,0x10000,-0x58000});
    for(unsigned i=0;i<3;++i)view_.position[i]=position[i]+offset[i];
    view_.rotation=matrix_transpose(rotation);view_.focal=214;view_.center_y=104;
}
DriverCamera::DriverCamera(unsigned preset,unsigned focal,bool introduction):preset_(preset),selected_(preset),focal_(focal),intro_(introduction){
    if(preset>2)throw std::invalid_argument("Invalid US camera preset");
    if(focal!=154 && focal!=214 && focal!=244)throw std::invalid_argument("Invalid US view volume");
    // Original init_camera and init_session_state, single-player viewport.
    view_.focal=intro_?214:focal_;view_.center_y=104;
}
void DriverCamera::update(const LongVector& position,const ShortVector& angles,int heading_delta,int frames,int seconds,unsigned rate,bool look_back,bool cycle){
    if((rate!=30 && rate!=60) || frames<0 || frames>int(rate)*9)throw std::invalid_argument("Invalid camera countdown");
    LongVector offset{};FixedMatrix rotation;in_car_=false;look_back_=look_back;
    view_.focal=intro_?214:focal_;
    if(intro_){
        // camera_update_countdown still renders the final intro frame when it
        // switches car_mode to driver; input applies on the following update.
        if(seconds<2)intro_=false;
        constexpr LongVector offsets_a[]={{0,65536,-89128},{0,117964,-445644},{0,170393,-1310720}};
        constexpr LongVector offsets_b[]={{0,104857,-314572},{0,117964,-445644},{0,170393,-1310720}};
        constexpr ShortVector angles_a[]={{-128,0,0},{-128,0,0},{0,2048,0}};
        constexpr ShortVector angles_b[]={{0,0,0},{0,0,0},{0,2048,0}};
        const auto* offsets=preset_==1?offsets_b:offsets_a;
        const auto* rotations=preset_==0?angles_a:angles_b;
        int frame=std::max(0,frames*(rate==60?1:2)-120);
        int duration=preset_==2?-1:108;unsigned segment=0;
        if(frame>=duration){frame-=duration;duration=preset_==2?443:336;segment=1;}
        if(frame>=duration)throw std::runtime_error("Camera intro beyond original keyframes");
        int fraction=frame*4096/duration;ShortVector angle{};
        for(unsigned j=0;j<3;++j){int delta=(int(rotations[segment+1][j])-rotations[segment][j])&4095;if(delta>=2048)delta-=4096;
            angle[j]=static_cast<std::int16_t>(rotations[segment][j]+((delta*fraction)>>12));
            offset[j]=offsets[segment][j]+static_cast<int>((std::int64_t(offsets[segment+1][j]-offsets[segment][j])*fraction)>>12);
        }
        angle[1]=static_cast<std::int16_t>(angle[1]+angles[1]);
        rotation=rotation_yxz(angle[1],angle[0],angle[2]);offset=rotate_long(rotation,offset);
    }else{
        // US camera_update_driver changes immediately; chase interpolation's
        // fraction is zero in camera_update_chase.
        if(cycle)selected_=(selected_+1)%3;
        in_car_=selected_==0;
        int pitch=in_car_?angles[0]:0,roll=in_car_?angles[2]:0;
        int yaw=angles[1]+(in_car_?0:heading_delta);
        if(look_back){yaw+=2048;pitch=-pitch;roll=-roll;}
        constexpr LongVector offsets[]={{0,0xcccc,0},{0,0x19999,-0x4cccc},{0,0x1cccc,-0x6cccc}};
        rotation=rotation_yxz(yaw,pitch,roll);offset=rotate_long(rotation,offsets[selected_]);
    }
    for(unsigned j=0;j<3;++j)view_.position[j]=position[j]+offset[j];
    view_.rotation=matrix_transpose(rotation);
}
}
