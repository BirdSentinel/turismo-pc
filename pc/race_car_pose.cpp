#include "race_car_pose.hpp"
#include "wheel_geometry.hpp"
#include "environment_map.hpp"
#include "model_transform.hpp"
#include <cmath>
#include <cstring>
#include <algorithm>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/car_pose.h"
void rotation_from_matrix(SVECTOR*,MATRIX*);
}
namespace turismo {
namespace {
PhysicsPose physics_pose(const CarPhys& p,bool ground){
    PhysicsPose out{};auto pos=ground?p.body_pos:p.pos;out.pos={pos[0],pos[1],pos[2]};
    // The ground basis's third row spans pad7c and f80 in the original struct.
    const auto* base=reinterpret_cast<const unsigned char*>(&p);
    auto offset=ground?offsetof(CarPhys,vec_a):offsetof(CarPhys,axis_x);
    std::memcpy(out.v,base+offset,sizeof(out.v));return out;
}
LongVector transform_offset(const FixedMatrix& m,const ShortVector& v){
    LongVector out{};for(unsigned r=0;r<3;++r){std::int64_t sum=0;for(unsigned c=0;c<3;++c)sum+=int(m[r*3+c])*int(v[c]);
        // Original unshifted MVMVA result, then arithmetic shift by eight.
        out[r]=static_cast<std::int32_t>(sum)>>8;}
    return out;
}
}
void update_race_car_pose(RaceCarPose& out,CarSlot& slot,const CarModel& model){
    static_assert(offsetof(CarSlot,phys)+offsetof(CarPhys,w)+offsetof(WheelPhys,surface_detail)==0xd9);
    // draw_car_model reads the first wheel's surface-detail byte at slot+0xd9.
    const auto lighting=slot.phys.w[0].surface_detail;
    out.light_clut_offset=lighting==0?512:lighting==2?256:0;
    out.environment_fade=static_cast<unsigned>(std::min<std::uint64_t>(std::uint64_t(slot.phys.travel)*4096/600000,4096));
    auto& p=slot.phys;auto phys=physics_pose(p,false),ground=physics_pose(p,true);RenderPose a{},b{};
    physics_to_render_pose(&a,&phys);physics_to_render_pose(&b,&ground);
    out.previous_position=out.position;
    std::copy_n(&a.m[0][0],9,out.rotation.begin());std::copy_n(&b.m[0][0],9,out.ground_rotation.begin());
    MATRIX matrix{};std::memcpy(matrix.m,a.m,sizeof(matrix.m));SVECTOR angles{};rotation_from_matrix(&angles,&matrix);
    out.angles={angles.vx,angles.vy,angles.vz};
    auto offset=transform_offset(out.rotation,{0,0,static_cast<short>(-p.cfg.c418)});
    const int av[]={a.pos.x,a.pos.y,a.pos.z},bv[]={b.pos.x,b.pos.y,b.pos.z};
    for(unsigned j=0;j<3;++j){out.position[j]=av[j]+offset[j];out.ground_position[j]=bv[j]+offset[j];out.delta[j]=out.position[j]-out.previous_position[j];slot.world_pos[j]=out.position[j];slot.world_rot[j]=out.angles[j];}
    slot.track_pos=static_cast<unsigned short>(p.course_sector);out.skid_level=0;
    for(unsigned j=0;j<4;++j){auto& w=p.w[j];int half_track=(j&2)?p.cfg.c1a:p.cfg.c18;
        ShortVector v{static_cast<short>((j&1)?half_track:-half_track),static_cast<short>(w.w0e-w.comp),model.wheel_positions[j].z};
        auto delta=transform_offset(out.rotation,v);for(unsigned k=0;k<3;++k)out.wheels[j][k]=out.position[k]+delta[k];
        slot.wheel_place[j].pos={out.wheels[j][0],out.wheels[j][1],out.wheels[j][2]};out.skid_level+=w.skid_volume*32;
    }
}
unsigned race_environment_level(const RaceCarPose& pose,const CourseView& camera){
    if(camera.focal<=0 || camera.detail_width()<=0)throw std::invalid_argument("Invalid reflection projection");
    std::array<std::int64_t,3> distance;
    for(unsigned i=0;i<3;++i)distance[i]=std::abs(std::int64_t(pose.position[i])-camera.position[i]);
    std::sort(distance.begin(),distance.end(),std::greater<>());
    auto approximate=(distance[0]+(distance[1]>>1)+(distance[2]>>2))>>8;
    // car_body_render consumes camera_set_frustum's squared Q12 scale.
    const auto scale=std::int64_t(camera.focal)*8192/camera.detail_width();
    const auto denominator=((((scale*scale)>>12)*16)>>8)*10;
    if(!denominator)return 0;
    const auto q=(approximate*4096)/denominator;
    const auto fade=4096-std::min(pose.environment_fade,4096u);
    return static_cast<unsigned>(std::clamp<std::int64_t>(((80-((q*80)>>12))*fade)>>12,0,64));
}
RaceCarDetail select_race_car_detail(const CarModel& model,const RaceCarPose& pose,const CourseView& camera,bool followed){
    if(camera.focal<=0 || camera.detail_width()<=0)throw std::invalid_argument("Invalid car LOD projection");
    const auto scale=std::int64_t(camera.focal)*8192/camera.detail_width(),scale_sq=(scale*scale)>>12;
    RaceCarDetail result;if(!scale_sq)return result;
    std::array<std::int64_t,3> magnitude;std::uint32_t sum=0;
    for(unsigned i=0;i<3;++i){
        const auto relative=static_cast<std::int32_t>(std::uint32_t(pose.position[i])-std::uint32_t(camera.position[i]));
        // select_lod loads these shifted coordinates into signed 16-bit GTE IRs.
        const auto component=static_cast<std::int16_t>(relative>>14);
        sum+=std::uint32_t(int(component)*int(component));magnitude[i]=std::abs(std::int64_t(relative));
    }
    const auto distance=static_cast<std::int32_t>((std::int64_t(static_cast<std::int32_t>(sum))*(0x1000000/scale_sq))>>12);
    for(unsigned i=0;i<model.lods.size();++i)if(distance<static_cast<std::int32_t>(model.lods[i].squared_switch_distance)){result.body=followed?0:int(i);break;}
    // car_body_render checks the distance cutoff before forcing the followed
    // car's near LOD. Wheels are omitted along with a culled body.
    if(result.body<0)return result;
    std::sort(magnitude.begin(),magnitude.end(),std::greater<>());
    const auto approximate=magnitude[0]+(magnitude[1]>>1)+(magnitude[2]>>2);
    const auto product=static_cast<std::int32_t>(std::uint32_t(approximate)*12u);
    const auto wheel_distance=std::int64_t(product)/scale;
    if(wheel_distance<=0x3fffff)result.wheels=wheel_distance>0x200000?4:wheel_distance>0x100000?3:wheel_distance>0x80000?2:wheel_distance>0x40000?1:0;
    return result;
}
ModelDrawStats append_race_car(ModelDrawQueue& queue,const CarModel& model,const CarPhys& car,const RaceCarPose& pose,const CourseView& camera,bool followed,RaceCarTexture texture){
    const auto detail=select_race_car_detail(model,pose,camera,followed);ModelDrawStats total;
    if(detail.body<0)return total;
    const auto& body=model.lods[detail.body];
    if(classify_model_bounds({body.bbox_min.x,body.bbox_min.y,body.bbox_min.z},
            {body.bbox_max.x,body.bbox_max.y,body.bbox_max.z},race_body_model_view(pose,camera,body.shift),camera)==CourseBlockVisibility::Outside)return total;
    auto add=[&](ModelDrawStats s){total.primitives+=s.primitives;total.triangles+=s.triangles;total.near_clipped+=s.near_clipped;total.environment_surfaces+=s.environment_surfaces;total.culled+=s.culled;};
    add(append_race_car_body(queue,model,pose,camera,unsigned(detail.body),texture));
    if(detail.wheels>=0)add(append_race_car_wheels(queue,car,pose,camera,unsigned(detail.wheels),texture));
    add(append_race_car_shadow(queue,model,pose,camera,unsigned(detail.body)));
    return total;
}
ModelDrawStats append_race_car_shadow(ModelDrawQueue& queue,const CarModel& model,const RaceCarPose& pose,const CourseView& camera,unsigned lod){
    // draw_car_model uses the ground placement, and emits the original opaque
    // black shadow mesh only for body LODs 0 and 1.
    if(lod>=2 || model.shadow.primitives.empty())return {};
    auto view=race_shadow_model_view(pose,camera,model.shadow.shift);
    const auto& mesh=model.shadow;
    auto visibility=classify_model_bounds({mesh.bbox_min.x,mesh.bbox_min.y,mesh.bbox_min.z},
        {mesh.bbox_max.x,mesh.bbox_max.y,mesh.bbox_max.z},view,camera);
    if(visibility==CourseBlockVisibility::Outside)return {};
    if(visibility==CourseBlockVisibility::Inside)view.clip_planes={};
    // render_shadow_mesh uses max(SZ), world depth >> 13, without the road's
    // sixteen-bucket offset. The decoded primitives already select max depth.
    view.ordering_bucket_size=32;
    return queue.append(model.shadow,view);
}
static ModelView race_model_view(const RaceCarPose& pose,const CourseView& camera,int mesh_shift,int extra_bits){
    LongVector relative{};
    for(unsigned i=0;i<3;++i){
        relative[i]=static_cast<std::int32_t>(std::uint32_t(pose.position[i])-std::uint32_t(camera.position[i]));
    }
    auto view=normalized_model_view(camera.rotation,pose.rotation,relative,mesh_shift,extra_bits);
    view.near_z=camera.focal/2+1;
    view.focal=camera.focal;view.center_x=camera.center_x;view.center_y=camera.center_y;
    view.flip_cull=camera.mirrored;view.clip_planes=course_clip_planes(camera);
    view.ordering_bucket_limit=camera.ordering_bucket_limit;
    return view;
}
ModelView race_body_model_view(const RaceCarPose& pose,const CourseView& camera,int mesh_shift){
    return race_model_view(pose,camera,mesh_shift,1);
}
ModelView race_shadow_model_view(const RaceCarPose& pose,const CourseView& camera,int mesh_shift){
    // render_shadow_mesh uses a 12-bit relative-position budget, whereas
    // car_body_render uses 13. Both normalize their fixed scale to 4096.
    auto ground=pose;ground.position=pose.ground_position;ground.rotation=pose.ground_rotation;
    return race_model_view(ground,camera,mesh_shift,0);
}
ModelDrawStats append_race_car_body(ModelDrawQueue& queue,const CarModel& model,const RaceCarPose& pose,const CourseView& camera,unsigned lod,RaceCarTexture texture){
    texture.clut+=pose.light_clut_offset;
    if(lod>=model.lods.size())throw std::out_of_range("Race car body LOD");
    auto view=race_body_model_view(pose,camera,model.lods[lod].shift);view.texture_page=texture.page;view.clut=texture.clut;
    const auto& mesh=model.lods[lod];
    auto visibility=classify_model_bounds({mesh.bbox_min.x,mesh.bbox_min.y,mesh.bbox_min.z},
        {mesh.bbox_max.x,mesh.bbox_max.y,mesh.bbox_max.z},view,camera);
    if(visibility==CourseBlockVisibility::Outside)return {};
    if(visibility==CourseBlockVisibility::Inside)view.clip_planes={};
    const auto level=race_environment_level(pose,camera);
    view.model_subdivision=visibility==CourseBlockVisibility::Inside;
    if(visibility==CourseBlockVisibility::Clipped)view.clipped_texture_subdivision=ClippedTextureSubdivision::Body;
    view.subdivision_width=camera.viewport_width;view.subdivision_height=camera.viewport_height;
    if(!level)return queue.append(model.lods[lod],view);
    // reset_car_render_lighting: 6-bit matrix shift, refrect.tim on
    // additive page 0x26 / CLUT 0x7fd3, with UV origin (64,64).
    auto environment_view=view;environment_view.rotation=matrix_multiply(camera.rotation,pose.rotation);
    return queue.append(environment_geometry(model.lods[lod],environment_view,level,0x26,0x7fd3),view);
}
ModelDrawStats append_race_car_wheels(ModelDrawQueue& queue,const CarPhys& car,const RaceCarPose& pose,const CourseView& camera,unsigned lod,RaceCarTexture texture){
    texture.clut+=pose.light_clut_offset;
    auto mesh=wheel_geometry(lod);ModelDrawStats total;short widths[2];std::memcpy(widths,car.cfg.pad48c,sizeof(widths));
    for(unsigned i=0;i<4;++i){unsigned axle=i/2;int radius=car.cfg.tire_radius[axle],width=widths[axle];
        if(radius<=0 || width<=0)throw std::invalid_argument("Invalid race wheel dimensions");
        int steer=axle?0:-car.steer_angle;steer+=(i&1)?-1024:1024;
        int spin=(i&1)?-car.w[i].spin_angle:car.w[i].spin_angle;
        auto rotation=rotation_yxz(steer,axle?car.cfg.c41e:car.cfg.c41c,spin);
        int aspect=width*4096/radius;
        for(unsigned row=0;row<3;++row)rotation[row*3+2]=static_cast<short>(std::clamp((int(rotation[row*3+2])*aspect)>>12,-32768,32767));
        LongVector delta{};for(unsigned j=0;j<3;++j)delta[j]=static_cast<std::int32_t>(std::uint32_t(pose.wheels[i][j])-std::uint32_t(camera.position[j]));
        auto view=wheel_camera_view(camera.rotation,matrix_multiply(pose.rotation,rotation),delta,radius);
        view.texture_page=texture.page;view.clut=texture.clut;view.flip_cull=camera.mirrored;
        view.focal=camera.focal;view.center_x=camera.center_x;view.center_y=camera.center_y;
        view.ordering_bucket_limit=camera.ordering_bucket_limit;
        auto stats=queue.append(mesh,view);total.primitives+=stats.primitives;total.triangles+=stats.triangles;total.near_clipped+=stats.near_clipped;total.culled+=stats.culled;
    }
    return total;
}
}
