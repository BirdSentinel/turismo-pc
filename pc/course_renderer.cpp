#include "model_bounds.hpp"
#include "course_renderer.hpp"
#include "course_surface.hpp"
#include "sky_projection.hpp"
#include "generated/native/gtmain_scene_strides.h"
#include "frame_profile.hpp"
#include <mutex>
#include <atomic>
#include <memory>
#include <thread>
#include <optional>
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <execution>
#include <stdexcept>
extern "C" {
int atan2_short(int,int);
extern short k_gtmain_cos_from_sin_q12_table[];
}
namespace turismo {
namespace {
unsigned half(const Bytes& data,std::size_t p) {
    if(p>data.size() || data.size()-p<2)throw std::runtime_error("Road mesh outside geometry");
    return data[p]|(unsigned(data[p+1])<<8);
}
unsigned word(const Bytes& data,std::size_t p){return half(data,p)|(half(data,p+2)<<16);}
}
CarModelLod decode_road_mesh(const RaceCourseAssets& assets,const RaceCourseAssets::Mesh& mesh,bool distant) {
    const auto& data=assets.geometry;CarModelLod out;
    for(unsigned i=0;i<mesh.vertex_count;++i) {
        auto p=mesh.vertices+i*8;
        // Course vertices use x,z,y order; the native model path uses x,y,z.
        out.vertices.push_back({static_cast<std::int16_t>(half(data,p)),static_cast<std::int16_t>(half(data,p+4)),static_cast<std::int16_t>(half(data,p+2)),0});
    }
    constexpr unsigned strides[8]={12,12,20,24,12,12,20,24};
    for(unsigned group=0;group<8;++group)for(unsigned i=0;i<mesh.counts[group];++i) {
        auto p=mesh.primitives[group]+i*strides[group];unsigned first=word(data,p),second=word(data,p+4);
        ModelPrimitive primitive;primitive.group=group;primitive.vertex_count=(group&1)?4:3;
        primitive.vertices={first&511,(first>>9)&511,(first>>18)&511,second&511};
        for(unsigned j=0;j<primitive.vertex_count;++j)if(primitive.vertices[j]>=out.vertices.size())throw std::runtime_error("Road vertex index");
        primitive.words[0]=first&0x80000000u;primitive.words[1]=0x80000000u;
        // course_block_draw: bucket=max(SZ)>>(5-matrix_shift), then
        // add (header>>23)&0x30. Native road vertices use world/256,
        // making one ordering-table bucket 32 native depth units.
        primitive.ordering_bias=((first>>23)&0x30)*32;
        primitive.course_fog=(second&0x08000000u)==0;
        primitive.words[3]=word(data,p+8);
        if(group&2) {
            unsigned extra=(group&4)?7:4;
            primitive.words[extra]=word(data,p+12);primitive.words[extra+1]=word(data,p+16);
            if(group&1)primitive.words[extra+2]=word(data,p+20);
        }
        if(group&4) {
            unsigned material=(second>>9)&16383;
            if(material>=assets.road_material_count)throw std::runtime_error("Road material index");
            auto uv=assets.road_materials+material*32+(distant?16:4);
            primitive.words[4]=word(data,uv);primitive.words[5]=word(data,uv+4);primitive.words[6]=word(data,uv+8);
            primitive.texture_override=true;primitive.texture_clut=primitive.words[4]>>16;primitive.texture_page=primitive.words[5]>>16;
            if(!distant){
                primitive.texture_area_threshold=half(data,assets.road_materials+material*32);
                for(unsigned j=0;j<3;++j)primitive.far_texture[j]=word(data,assets.road_materials+material*32+16+j*4);
            }
        }
        out.primitives.push_back(primitive);
    }
    return out;
}
CarModelLod decode_scene_mesh(const RaceCourseAssets& assets,const RaceCourseAssets::Mesh& mesh) {
    const auto& data=assets.geometry;CarModelLod out;
    out.shift=static_cast<std::int16_t>(half(data,mesh.header+84));
    out.bbox_min={static_cast<std::int16_t>(half(data,mesh.header+68)),static_cast<std::int16_t>(half(data,mesh.header+70)),static_cast<std::int16_t>(half(data,mesh.header+72)),0};
    out.bbox_max={static_cast<std::int16_t>(half(data,mesh.header+76)),static_cast<std::int16_t>(half(data,mesh.header+78)),static_cast<std::int16_t>(half(data,mesh.header+80)),0};
    for(unsigned i=0;i<mesh.vertex_count;++i) {
        auto p=mesh.vertices+i*8;
        out.vertices.push_back({static_cast<std::int16_t>(half(data,p)),static_cast<std::int16_t>(half(data,p+2)),static_cast<std::int16_t>(half(data,p+4)),0});
    }
    for(unsigned group=0;group<8;++group)for(unsigned i=0;i<mesh.counts[group];++i) {
        auto p=mesh.primitives[group]+i*native_scene_strides[group];unsigned first=word(data,p),second=word(data,p+4);
        ModelPrimitive primitive;primitive.group=group;primitive.vertex_count=(group&1)?4:3;
        // Scene meshes use ten-bit indices, unlike the road's nine-bit fields.
        primitive.vertices={first&1023,(first>>10)&1023,(first>>20)&1023,second&1023};
        for(unsigned j=0;j<primitive.vertex_count;++j)if(primitive.vertices[j]>=out.vertices.size())throw std::runtime_error("Scene vertex index");
        primitive.words[0]=first&0x80000000u;primitive.words[1]=(first&0x40000000u)<<1;
        // Both original scene paths add 0x60 OT buckets when bit 30
        // selects maximum vertex depth. One world/256 bucket is 32 units.
        primitive.ordering_bias=(first&0x40000000u)?96*32:0;
        primitive.course_fog=(second&0x400u)==0;
        primitive.words[3]=word(data,p+8);
        if(group&2) {
            unsigned extra=(group&4)?7:4,offset=(group&4)?24:12;
            primitive.words[extra]=word(data,p+offset);primitive.words[extra+1]=word(data,p+offset+4);
            if(group&1)primitive.words[extra+2]=word(data,p+offset+8);
        }
        if(group&4) {
            primitive.words[4]=word(data,p+12);primitive.words[5]=word(data,p+16);primitive.words[6]=word(data,p+20);
            primitive.texture_override=true;primitive.texture_clut=primitive.words[4]>>16;primitive.texture_page=primitive.words[5]>>16;
        }
        out.primitives.push_back(primitive);
    }
    return out;
}
int course_billboard_yaw(const FixedMatrix& view){
    // camera_build_view_rotation extracts angles from the camera basis before
    // transposing it. These are rotation_from_matrix's yaw operands, including
    // its singular branch, expressed in our transposed view convention.
    int magnitude=std::abs(int(view[5]));
    if(magnitude>=4096 || k_gtmain_cos_from_sin_q12_table[magnitude]==0)
        return atan2_short(-int(view[3]),-int(view[5]));
    return atan2_short(view[6],view[8]);
}
void append_course_billboards(CarModelLod& out,const RaceCourseAssets& assets,const RaceCourseAssets::Mesh& mesh,int yaw,bool road) {
    const auto& data=assets.geometry;
    for(unsigned i=0;i<mesh.billboard_count;++i) {
        auto p=mesh.billboards+i*(road?16:28);
        int x=static_cast<std::int16_t>(half(data,p));
        int y=static_cast<std::int16_t>(half(data,p+(road?4:2)));
        int z=static_cast<std::int16_t>(half(data,p+(road?2:4)));
        int width=static_cast<std::int16_t>(half(data,p+8)),height=half(data,p+10);
        // The original uses sin(yaw)/2 and cos(yaw)/2: stored width is full width.
        int dx=(int(width)*(fixed_cos(yaw)/2))>>12;
        int dz=(int(width)*(fixed_sin(yaw)/2))>>12;
        auto base=static_cast<unsigned>(out.vertices.size());
        auto vertex=[&](int vx,int vy,int vz){return ModelVector{static_cast<std::int16_t>(vx),static_cast<std::int16_t>(vy),static_cast<std::int16_t>(vz),0};};
        out.vertices.push_back(vertex(x-dx,y+height,z+dz));
        out.vertices.push_back(vertex(x+dx,y+height,z-dz));
        out.vertices.push_back(vertex(x+dx,y,z-dz));
        out.vertices.push_back(vertex(x-dx,y,z+dz));
        ModelPrimitive primitive;primitive.group=5;primitive.vertex_count=4;
        primitive.vertices={base,base+1,base+2,base+3};primitive.average_depth=true;
        // Road billboards always use the depth-cue table; scene billboards
        // opt out with bit 0 of their flags (the road field is a material ID).
        primitive.course_fog=road || !(half(data,p+6)&1);
        primitive.words[3]=word(data,p+12);
        auto uv=p+16;
        if(road) {
            unsigned material=half(data,p+6);
            if(material>=assets.road_material_count)throw std::runtime_error("Road billboard material index");
            uv=assets.road_materials+material*32+4;
        }
        primitive.words[4]=word(data,uv);primitive.words[5]=word(data,uv+4);
        auto packed=word(data,uv+8);
        // Billboard packets emit low UV2 before high UV3. The common model
        // representation stores these in the opposite halfword order.
        primitive.words[6]=(packed<<16)|(packed>>16);
        primitive.texture_override=true;primitive.texture_clut=primitive.words[4]>>16;primitive.texture_page=primitive.words[5]>>16;
        out.primitives.push_back(primitive);
    }
}
std::vector<CourseLightFlare> decode_course_flares(const RaceCourseAssets& assets,const RaceCourseAssets::Mesh& mesh,bool road) {
    const auto& data=assets.geometry;
    if(mesh.flares>data.size() || mesh.flare_count>(data.size()-mesh.flares)/20)
        throw std::runtime_error("Course light flares outside geometry");
    std::vector<CourseLightFlare> result;result.reserve(mesh.flare_count);
    // Both original flare routines consume 20 bytes: position/radius,
    // Q12 direction/padding, RGB. Road records use x,z,y, like road vertices.
    for(unsigned i=0;i<mesh.flare_count;++i){auto at=mesh.flares+std::size_t(i)*20;
        CourseLightFlare flare;
        for(unsigned j=0;j<3;++j){auto axis=road && j?3-j:j;
            flare.position[j]=static_cast<std::int16_t>(half(data,at+axis*2));
            flare.direction[j]=static_cast<std::int16_t>(half(data,at+8+axis*2));
        }
        flare.radius=half(data,at+6);flare.color=word(data,at+16);
        result.push_back(flare);
    }return result;
}
int course_flare_facing(const CourseLightFlare& flare,const ShortVector& origin,const LongVector& camera,unsigned shift){
    if(shift>31)throw std::invalid_argument("Invalid road flare shift");
    std::array<int,3> magnitude{};std::int64_t point_dot=0,origin_dot=0;
    for(unsigned axis=0;axis<3;++axis){
        magnitude[axis]=std::abs(std::clamp(camera[axis],-32768,32767));
        point_dot+=std::int64_t(flare.position[axis])*flare.direction[axis];
        origin_dot+=std::int64_t(origin[axis])*flare.direction[axis];
    }
    std::sort(magnitude.begin(),magnitude.end());
    int distance=magnitude[2]+(magnitude[1]>>1)+(magnitude[0]>>2);
    distance+=distance>>2;
    // Preserve the two MVMVA MAC results and their separate arithmetic shifts.
    auto facing=((origin_dot>>12)>>shift)-(point_dot>>12);
    facing+=facing>>2;
    if(distance<=0 || facing<=0)return 0;
    while(distance>32767){distance>>=1;facing>>=1;}
    // The packet shape indexes a 4098-entry cosine table. Keep its domain
    // bounded even for malformed/non-unit direction records.
    return int(std::clamp<std::int64_t>((facing*4096)/distance,0,4096));
}
int scene_flare_radius(unsigned radius,unsigned cue,int shift){
    // 8002E32C loads the shift with LHU, then uses SLLV. Preserve its low-five
    // shift bits and the signed-short IR inputs to GPF, including negative
    // stored depth exponents; do not replace this with floating-point scaling.
    unsigned bits=unsigned(shift)&31;
    auto a=static_cast<std::int16_t>(std::uint32_t(radius)<<bits);
    auto b=static_cast<std::int16_t>(std::uint32_t(cue)<<bits);
    return int(std::clamp<std::int64_t>((std::int64_t(a)*b)>>12,0,32767));
}
unsigned append_course_flares(ModelDrawQueue& queue,const RaceCourseAssets& assets,const RaceCourseAssets::Mesh& mesh,const ModelView& view,bool road) {
    unsigned drawn=0;
    bool normalized=(road && view.road_projection) || (!road && view.scene_projection);
    for(const auto& flare:decode_course_flares(assets,mesh,road)){
        std::array<double,3> camera{},direction{};
        for(unsigned row=0;row<3;++row){camera[row]=view.translation[row];
            for(unsigned col=0;col<3;++col){camera[row]+=view.rotation[row*3+col]*flare.position[col]*view.vertex_scale[col]/4096.0;
                direction[row]+=double(view.rotation[row*3+col])*flare.direction[col]/4096.0;}
        }
        if(normalized){
            for(unsigned row=0;row<3;++row){
                std::int64_t sum=std::int64_t(view.translation[row])*4096;
                for(unsigned col=0;col<3;++col)sum+=std::int64_t(view.rotation[row*3+col])*flare.position[col];
                camera[row]=row==1?-double((-sum)>>12):double(sum>>12);
                // Facing is measured against an unscaled direction vector.
                direction[row]*=view.ordering_depth_scale;
            }
        }
        // The original uses a sorted-component distance estimate rather than
        // a square root. Back-facing and zero-direction records emit no light.
        auto components=camera;for(auto& c:components)c=std::abs(c);std::sort(components.begin(),components.end());
        double distance=components[2]+components[1]/2+components[0]/4,dot=0;
        for(unsigned i=0;i<3;++i)dot-=camera[i]*direction[i];
        if(camera[2]<view.near_z || distance<=0)continue;
        int facing=std::clamp(int(dot/distance),0,4096);
        if(normalized)facing=course_flare_facing(flare,view.flare_camera_origin,
            {int(camera[0]),int(camera[1]),int(camera[2])},road?std::bit_width(unsigned(view.ordering_depth_scale))-1:view.scene_flare_matrix_shift);
        if(facing<=0)continue;
        int x=int(view.center_x+camera[0]*view.focal/camera[2]),y=int(view.center_y-camera[1]*view.focal/camera[2]);
        if(!normalized && (x< -1024 || x>1023 || y< -1024 || y>1023))continue;
        // DQA=2048, DQB=0 in the original: IR0 = min(4096,32768*H/Z).
        int cue=std::clamp(int(32768.0*view.focal/camera[2]),0,4096);
        int radius=int(std::clamp(double(flare.radius)*view.vertex_scale[0]*cue/4096,0.0,32767.0));
        if(normalized){
            auto projected=project_sky_vertex(int(camera[0]),-int(camera[1]),int(camera[2]),view.focal,view.center_x,view.center_y);
            if(projected.error)continue;
            x=static_cast<std::int16_t>(projected.xy);y=static_cast<std::int16_t>(projected.xy>>16);
            // draw_course_light_flares shifts both IR0 and the unsigned radius
            // by the block shift before its GPF multiplication.
            cue=int(std::min(4096u,sky_projection_ratio(view.focal,unsigned(camera[2]))/2));
            if(road){auto factor=unsigned(view.ordering_depth_scale);
                radius=int(std::min<std::uint64_t>(32767,(std::uint64_t(flare.radius/factor)*(unsigned(cue)/factor))>>12));}
            else radius=scene_flare_radius(flare.radius,unsigned(cue),view.scene_flare_size_shift);
        }
        auto depth=normalized?std::min(camera[2],32767.0):camera[2];
        queue.append_light_flare(x,y,radius,facing,flare.color,model_ordering_depth(depth*view.ordering_depth_scale,view),view.focal);
        ++drawn;
    }return drawn;
}
void apply_race_draw_distance(CourseView& view,int factor){
    if(factor<=1)return;
    // The original LOD tests compare (distance * width / focal)^2 against
    // per-model thresholds; a width divided by N moves every switch N times
    // further away. Far blocks (visibility kind 3) normally draw flares only;
    // their full meshes exist (original replay zooms draw them).
    view.draw_distance=factor;
    view.lod_width=std::max(1,view.detail_width()/factor);
    view.detailed_far_blocks=true;
    view.ordering_bucket_limit=1u<<20;
}
int select_scene_lod(const std::vector<RaceCourseAssets::Lod>& lods,const LongVector& relative,int size,int focal,int width) {
    if(width<=0 || focal<=0 || size<=0)return -1;
    // gtmain_select_lod's camera field at offset 28 is scale_sq, as set
    // by camera_set_frustum: (projection / half screen width)^2, Q12.
    auto scale=(std::int64_t(focal)<<13)/width;
    auto scale_sq=scale*scale>>12;
    auto denominator=((std::int64_t(size)*16*scale_sq)>>12)>>4;
    if(denominator<=0)return -1;
    auto reciprocal=0x1000000/denominator;std::int64_t sum=0;
    for(auto component:relative){auto x=static_cast<std::int16_t>(component>>14);sum+=std::int64_t(x)*x;}
    auto distance=static_cast<std::int32_t>((sum*reciprocal)>>12);
    for(unsigned i=0;i<lods.size();++i)if(distance<static_cast<std::int32_t>(lods[i].squared_distance))return static_cast<int>(i);
    return -1;
}
CourseVisibility select_course_visibility(const RaceCourseAssets& assets,unsigned sector,bool detailed_far_blocks){
    if(sector>=assets.blocks.size())throw std::out_of_range("Visible course sector");CourseVisibility result;
    for(auto entry:assets.blocks[sector].visibility){unsigned block=entry&0x3fff,kind=entry>>14;
        if(block>=assets.blocks.size())throw std::out_of_range("Visible course block");
        // draw_course_blocks accumulates object flags even before frustum culling.
        result.object_mask|=word(assets.geometry,assets.blocks[block].header+12);
        result.flare_blocks.push_back(block);
        // Kind 3 normally draws only light flares, not the road mesh. Original
        // replay zooms use full geometry when projection distance is >= 387.
        if(kind<3 || detailed_far_blocks)result.geometry_blocks.push_back(block);
    }return result;
}
std::array<ShortVector,4> course_clip_planes(const CourseView& view){
    ModelView projection;projection.focal=view.focal;projection.center_x=view.center_x;projection.center_y=view.center_y;
    projection.subdivision_width=view.viewport_width;projection.subdivision_height=view.viewport_height;
    return model_clip_planes(projection,view.margin_x,view.margin_y);
}
CourseBlockVisibility classify_course_block(const RaceCourseAssets& assets,unsigned block,const CourseView& view){
    auto planes=course_clip_planes(view);
    auto at=assets.blocks.at(block).header+(view.mirrored?0x6c:0x44);
    unsigned all=0x3f,any=0,all_screen=0x1e;
    for(unsigned k=0;k<8;++k){
        LongVector delta{
            static_cast<std::int32_t>(word(assets.geometry,at+(k&3)*8)-std::uint32_t(view.position[0])),
            static_cast<std::int32_t>(word(assets.geometry,at+32+(k>>2)*4)-std::uint32_t(view.position[1])),
            static_cast<std::int32_t>(word(assets.geometry,at+(k&3)*8+4)-std::uint32_t(view.position[2]))};
        std::uint32_t magnitude=0;
        for(auto d:delta)magnitude|=d<0?std::uint32_t(-std::int64_t(d)):std::uint32_t(d);
        int shift=int(std::bit_width(magnitude))-13;
        ShortVector packed{};
        for(unsigned axis=0;axis<3;++axis)packed[axis]=static_cast<std::int16_t>(shift>=0?delta[axis]>>shift:std::int64_t(delta[axis])*(std::int64_t(1)<<-shift));
        LongVector raw{};
        for(unsigned row=0;row<3;++row){
            std::int64_t sum=0;for(unsigned col=0;col<3;++col)sum+=std::int64_t(view.rotation[row*3+col])*packed[col];
            // gte_load_matrix_neg_y negates the row before RTPS rounds it.
            raw[row]=static_cast<int>((row==1?-sum:sum)>>12);
        }
        int x=std::clamp(raw[0],-32768,32767),y=std::clamp(raw[1],-32768,32767),z=std::clamp(raw[2],-32768,32767);
        unsigned flags=z<((view.focal>>1)+1)?1u:0u;
        for(unsigned i=0;i<4;++i){const auto& plane=planes[i];
            if(std::int64_t(plane[0])*x-std::int64_t(plane[1])*y+std::int64_t(plane[2])*z<0)flags|=2u<<i;
        }
        // frustum_cull_points also intersects the unpadded screen outcodes.
        // A failed/saturated projection cannot contribute to that rejection.
        // Original RTPS uses UNR division and FLAG.31, including saturated
        // IR/coordinates, rather than a rational screen-boundary estimate.
        unsigned screen=0;
        auto projected=project_sky_vertex(raw[0],raw[1],raw[2],view.focal,view.center_x,view.center_y);
        if(projected.error)flags|=32;
        else{
            int sx=static_cast<std::int16_t>(projected.xy),sy=static_cast<std::int16_t>(projected.xy>>16);
            screen=(sx<0?2u:0u)|(sx>=view.viewport_width?4u:0u)|(sy<0?8u:0u)|(sy>=view.viewport_height?16u:0u);
        }
        all&=flags;any|=flags;all_screen&=screen;
    }
    if((all|all_screen)&31)return CourseBlockVisibility::Outside;
    return any?CourseBlockVisibility::Clipped:CourseBlockVisibility::Inside;
}
CourseVisibility select_course_visibility(const RaceCourseAssets& assets,const CourseView& view){
    unsigned sector=view.sector?*view.sector:find_course_sector(assets,view.position);
    const auto& entries=assets.blocks.at(sector).visibility;
    std::array<std::vector<unsigned>,3> batches;CourseVisibility result;
    for(auto entry:entries){
        unsigned block=entry&0x3fff,kind=entry>>14;
        result.object_mask|=word(assets.geometry,assets.blocks.at(block).header+12);
        auto visibility=classify_course_block(assets,block,view);
        if(visibility==CourseBlockVisibility::Outside)continue;
        unsigned batch=kind==3?2:visibility==CourseBlockVisibility::Clipped?1:0;
        if(batches[batch].size()<(view.draw_distance>1?4096u:64u))batches[batch].push_back(block);
    }
    result.clipped_blocks=batches[1];
    if(view.draw_distance>1 && !view.mirrored){
        // PC draw-distance extension. The per-sector list above is the PS1's
        // hand-made potentially-visible set, sized for its fog and polygon
        // budget, so pieces of track appear just ahead of the car. Add every
        // other block within draw_distance times the list's own reach that
        // survives the frustum test. They join the far batch (depth-sorted
        // per primitive like the original far blocks); clipped ones also get
        // side clipping so their vertices stay inside the GPU range.
        auto center_distance=[&](unsigned block){
            const auto at=assets.blocks[block].header;double sum=0;
            for(unsigned axis=0;axis<3;++axis){
                const double d=double(std::int32_t(word(assets.geometry,at+48+axis*4)-std::uint32_t(view.position[axis])));
                sum+=d*d;
            }
            return std::sqrt(sum);
        };
        std::vector<bool> listed(assets.blocks.size(),false);double reach=0;
        for(auto entry:entries){unsigned block=entry&0x3fff;listed[block]=true;
            reach=std::max(reach,center_distance(block)+double(std::int32_t(word(assets.geometry,assets.blocks[block].header+44))));}
        const double limit=reach*view.draw_distance;
        for(unsigned block=0;block<assets.blocks.size();++block){
            if(listed[block])continue;
            const double radius=double(std::int32_t(word(assets.geometry,assets.blocks[block].header+44)));
            if(center_distance(block)-radius>limit)continue;
            auto visibility=classify_course_block(assets,block,view);
            if(visibility==CourseBlockVisibility::Outside)continue;
            result.object_mask|=word(assets.geometry,assets.blocks[block].header+12);
            batches[2].push_back(block);
        }
        for(auto block:batches[2])
            if(classify_course_block(assets,block,view)==CourseBlockVisibility::Clipped)result.clipped_blocks.push_back(block);
    }
    // Original draw_course_blocks emits the clipped list first, then the
    // fully inside list. Equal OT buckets retain this prepend order.
    for(unsigned batch:{1u,0u,2u}){
        if(batch==2 && view.mirrored)continue;
        for(auto block:batches[batch]){
            result.flare_blocks.push_back(block);
            if(batch!=2 || view.detailed_far_blocks)result.geometry_blocks.push_back(block);
        }
    }
    return result;
}
int course_block_near_z(const RaceCourseAssets& assets,unsigned block,const CourseView& view) {
    if(view.focal<=0 || view.focal>32767)throw std::invalid_argument("Invalid course projection");
    auto at=assets.blocks.at(block).header;
    auto radius=static_cast<std::int32_t>(word(assets.geometry,at+44));
    std::uint64_t distance=std::int64_t(radius)*radius;
    for(unsigned axis=0;axis<3;++axis){
        auto delta=static_cast<std::int32_t>(word(assets.geometry,at+48+axis*4)-static_cast<std::uint32_t>(view.position[axis]));
        distance+=std::int64_t(delta)*delta;
    }
    unsigned shift=0;
    // setup_course_block_matrix divides camera-space coordinates by 2^n.
    // copy_camera retains camera_set_frustum's unscaled near plane. Our road
    // vertices remain in world/256 units, so move that plane back by 2^n.
    while(distance>0x400000000000ULL){distance>>=2;++shift;}
    return ((view.focal>>1)+1)*(1<<shift);
}
ModelView course_block_model_view(const RaceCourseAssets& assets,unsigned block,const CourseView& camera){
    const int near=(camera.focal>>1)+1;
    unsigned factor=unsigned(course_block_near_z(assets,block,camera)/near);
    unsigned shift=std::bit_width(factor)-1;
    auto at=assets.blocks.at(block).header;
    LongVector camera_low{},target_low{},coarse{};
    for(unsigned axis=0;axis<3;++axis){
        auto target=static_cast<std::int32_t>(word(assets.geometry,at+48+axis*4));
        auto origin=std::uint32_t(camera.position[axis])&0xfff00000u;
        camera_low[axis]=(std::uint32_t(camera.position[axis])&0xfffff)>>8;
        target_low[axis]=(std::uint32_t(target)&0xfffff)>>8;
        coarse[axis]=static_cast<std::int32_t>(std::uint32_t(target)-origin)>>20;
    }
    ModelView view;view.road_projection=true;view.ordering_depth_scale=factor;
    for(unsigned axis=0;axis<3;++axis){
        auto origin=word(assets.geometry,at+48+axis*4)&0xfff00000u;
        auto relative=static_cast<std::int32_t>(std::uint32_t(camera.position[axis])-origin);
        view.flare_camera_origin[axis]=static_cast<short>(relative>>(shift+8));
    }
    // Both vertices and the stored eye use native xyz here. The original
    // road uses xzy and swaps the first two fallback operands, cancelling
    // the determinant's axis-swap sign.
    view.backface_camera_origin=view.flare_camera_origin;view.backface_mode=ModelBackface::Road;
    view.near_z=near;view.focal=camera.focal;view.center_x=camera.center_x;view.center_y=camera.center_y;
    // setup_course_block_matrix retains three separate matrix products.
    // Combining them into one rotated delta loses their intermediate rounding.
    for(unsigned row=0;row<3;++row){
        std::int64_t low=0,large=0,unscaled=0,scaled=0;
        for(unsigned col=0;col<3;++col){
            int r=camera.rotation[row*3+col],down=row==1?-r:r;
            int shrunk=down>>shift;
            view.rotation[row*3+col]=static_cast<short>(row==1?-shrunk:shrunk);
            low+=std::int64_t(r)*camera_low[col];large+=std::int64_t(r)*coarse[col];
            unscaled+=std::int64_t(down)*target_low[col];scaled+=std::int64_t(shrunk)*target_low[col];
        }
        auto lv=std::clamp<std::int64_t>(low>>12,-32768,32767);
        auto base=((unscaled>>12)>>shift)-(scaled>>12);
        auto distance=(large-lv)>>shift;
        auto down=base+(row==1?-distance:distance);
        view.translation[row]=static_cast<int>(row==1?-down:down);
    }
    // Precise-mode equivalent: the base term only compensates rounding, and
    // the camera keeps its low eight position bits instead of truncating.
    view.has_precise=true;
    const double scale=std::ldexp(1.0,-int(shift));
    for(unsigned row=0;row<3;++row){
        double sum=0;
        for(unsigned col=0;col<3;++col){
            const double r=camera.rotation[row*3+col]/4096.0;
            view.precise_rotation[row*3+col]=r*scale;
            const double camera_fine=double(std::uint32_t(camera.position[col])&0xfffff)/256.0;
            sum+=r*(double(coarse[col])*4096.0-camera_fine);
        }
        view.precise_translation[row]=sum*scale;
    }
    return view;
}
ModelView scene_object_model_view(const RaceCourseAssets::Object& object,int mesh_shift,const CourseView& camera){
    if(object.size<=0 || mesh_shift<0 || mesh_shift>30)throw std::invalid_argument("Invalid scene object scale");
    unsigned scale=unsigned(object.size)*16,extent=0;
    int exponent=int(std::bit_width(scale))-1;
    LongVector relative{};
    for(unsigned axis=0;axis<3;++axis){
        relative[axis]=static_cast<std::int32_t>(std::uint32_t(object.position[axis])-std::uint32_t(camera.position[axis]));
        extent|=unsigned(relative[axis]<0?-std::int64_t(relative[axis]):relative[axis]);
    }
    int minimum=mesh_shift+exponent-16;
    int bits=std::max(int(std::bit_width(extent))-1,minimum);
    int matrix_shift=bits-minimum,position_shift=std::max(bits-12,0);
    int adjustment=exponent-12;
    scale=adjustment>0?scale>>adjustment:scale<<-adjustment;
    auto world=rotation_yxz(object.angles[1],object.angles[0],object.angles[2]);
    for(unsigned row=0;row<3;++row)for(unsigned col=0;col<3;++col)
        world[row*3+col]=static_cast<short>(std::clamp((int(world[row*3+col])*object.scale[row])>>12,-32768,32767));
    ModelView view;view.scene_projection=true;view.rotation=matrix_multiply(camera.rotation,world);
    for(auto& coefficient:view.rotation)coefficient=static_cast<short>(std::clamp((int(coefficient)*int(scale))>>12,-32768,32767)>>(matrix_shift&31));
    ShortVector reduced{};for(unsigned axis=0;axis<3;++axis)reduced[axis]=static_cast<short>(relative[axis]>>position_shift);
    auto inverse=matrix_transpose(world);
    for(auto& coefficient:inverse)coefficient=static_cast<short>(std::clamp((-int(coefficient)*int(scale))>>12,-32768,32767));
    view.flare_camera_origin=rotate_short(inverse,reduced);
    view.backface_camera_origin=view.flare_camera_origin;view.backface_mode=ModelBackface::World;
    view.scene_flare_matrix_shift=unsigned(matrix_shift)&31;view.scene_flare_size_shift=20-bits;
    for(unsigned row=0;row<3;++row){
        std::int64_t sum=0;for(unsigned col=0;col<3;++col)sum+=std::int64_t(camera.rotation[row*3+col])*reduced[col];
        if(row==1)sum=-sum;
        int value=int(std::clamp<std::int64_t>(sum>>12,-32768,32767));
        view.translation[row]=row==1?-value:value;
    }
    view.ordering_depth_scale=std::ldexp(1.0,position_shift-8);view.ordering_bucket_size=32;
    {
        // Precise-mode equivalent without the scale/shift truncation.
        auto basis=rotation_yxz(object.angles[1],object.angles[0],object.angles[2]);
        const double full_scale=double(unsigned(object.size)*16)*std::ldexp(1.0,-exponent); // == scale/4096 before narrowing
        view.has_precise=true;
        for(unsigned row=0;row<3;++row){
            double translation=0;
            for(unsigned k=0;k<3;++k)translation+=camera.rotation[row*3+k]/4096.0*double(relative[k])*std::ldexp(1.0,-position_shift);
            view.precise_translation[row]=translation;
            for(unsigned col=0;col<3;++col){
                double sum=0;
                for(unsigned k=0;k<3;++k)sum+=camera.rotation[row*3+k]/4096.0*(basis[k*3+col]/4096.0*object.scale[k]/4096.0);
                view.precise_rotation[row*3+col]=sum*full_scale*std::ldexp(1.0,-matrix_shift);
            }
        }
    }
    view.focal=camera.focal;view.center_x=camera.center_x;view.center_y=camera.center_y;
    view.near_z=(camera.focal>>1)+1;view.flip_cull=camera.mirrored;
    return view;
}
CourseBlockVisibility classify_scene_object(const RaceCourseAssets& assets,const RaceCourseAssets::Mesh& mesh,const ModelView& model,const CourseView& camera){
    ShortVector low{},high{};
    for(unsigned axis=0;axis<3;++axis){
        low[axis]=static_cast<short>(half(assets.geometry,mesh.header+68+axis*2));
        high[axis]=static_cast<short>(half(assets.geometry,mesh.header+76+axis*2));
    }
    return classify_model_bounds(low,high,model,camera);
}
CourseBlockVisibility classify_model_bounds(const ShortVector& low,const ShortVector& high,const ModelView& model,const CourseView& camera){
    const auto result=classify_model_box(low,high,model,course_clip_planes(camera),camera.viewport_width,camera.viewport_height);
    if(result==ModelBoxVisibility::Outside)return CourseBlockVisibility::Outside;
    return result==ModelBoxVisibility::Inside?CourseBlockVisibility::Inside:CourseBlockVisibility::Clipped;
}
// Decoded meshes depend only on the course data: decode each one once.
struct CourseMeshCache {
    std::vector<std::atomic<const CarModelLod*>> road,scene;
    CourseMeshCache(std::size_t blocks,std::size_t scenes):road(blocks*2),scene(scenes){}
    ~CourseMeshCache(){for(auto& p:road)delete p.load();for(auto& p:scene)delete p.load();}
    template<class Decode> static const CarModelLod& get(std::atomic<const CarModelLod*>& slot,Decode decode){
        if(auto p=slot.load(std::memory_order_acquire))return *p;
        auto made=std::make_unique<const CarModelLod>(decode());
        const CarModelLod* expected=nullptr;
        if(slot.compare_exchange_strong(expected,made.get(),std::memory_order_acq_rel))return *made.release();
        return *expected;
    }
};
std::shared_ptr<CourseMeshCache> make_course_mesh_cache(const RaceCourseAssets& assets){
    return std::make_shared<CourseMeshCache>(assets.blocks.size(),assets.scene_meshes.size());
}
namespace {
const CarModelLod& cached_road_mesh(const RaceCourseAssets& assets,unsigned block,bool mirrored){
    const auto& source=assets.blocks.at(block).meshes[mirrored?1:0];
    if(!assets.mesh_cache)throw std::logic_error("Course mesh cache missing");
    return CourseMeshCache::get(assets.mesh_cache->road.at(std::size_t(block)*2+(mirrored?1:0)),[&]{return decode_road_mesh(assets,source);});
}
const CarModelLod& cached_scene_mesh(const RaceCourseAssets& assets,unsigned index){
    if(!assets.mesh_cache)throw std::logic_error("Course mesh cache missing");
    return CourseMeshCache::get(assets.mesh_cache->scene.at(index),[&]{return decode_scene_mesh(assets,assets.scene_meshes.at(index));});
}
// Appends a cached mesh plus its camera-facing billboards. The billboards
// only use their own four vertices each and come after the mesh's own
// primitives, so a separate append of a billboard-only mesh queues exactly
// what one append of the combined mesh did.
ModelDrawStats append_with_billboards(ModelDrawQueue& queue,const CarModelLod& mesh,const RaceCourseAssets& assets,const RaceCourseAssets::Mesh& source,bool billboards,int yaw,bool road,const ModelView& view){
    auto stats=queue.append(mesh,view);
    if(!billboards || !source.billboard_count)return stats;
    CarModelLod extra;append_course_billboards(extra,assets,source,yaw,road);
    auto more=queue.append(extra,view);
    stats.primitives+=more.primitives;stats.triangles+=more.triangles;stats.near_clipped+=more.near_clipped;
    stats.environment_surfaces+=more.environment_surfaces;stats.culled+=more.culled;
    return stats;
}
// Per-thread-chunk queues reused across frames (their buffers keep their
// capacity); a nested or concurrent call simply allocates its own.
struct QueuePool {std::mutex lock;std::vector<ModelDrawQueue> queues;};
QueuePool& road_queue_pool(){static QueuePool pool;return pool;}
}
ModelDrawStats append_road(ModelDrawQueue& queue,const RaceCourseAssets& assets,const CourseView& view) {
    // All blocks share a packet queue: intersecting depth ranges must not
    // become separate draw calls ordered only by their block centers.
    ModelDrawStats total;
    std::optional<ProfileScope> section(std::in_place,ProfileSection::RoadVisibility);
    auto visibility=select_course_visibility(assets,view);
    auto clip_planes=course_clip_planes(view);
    int yaw=course_billboard_yaw(view.rotation);
    auto road_block=[&](unsigned i,ModelDrawQueue& queue)->ModelDrawStats {
        auto model_view=course_block_model_view(assets,i,view);
        model_view.flip_cull=view.mirrored;
        model_view.focal=view.focal;model_view.center_x=view.center_x;model_view.center_y=view.center_y;
        model_view.ordering_bucket_size=32;model_view.ordering_bucket_limit=view.ordering_bucket_limit;
        model_view.texture_lod_scale=view.draw_distance*view.draw_distance;
        model_view.road_subdivision=true;
        model_view.road_clipped=std::find(visibility.clipped_blocks.begin(),visibility.clipped_blocks.end(),i)!=visibility.clipped_blocks.end();
        if(model_view.road_clipped){model_view.clip_planes=clip_planes;model_view.clipped_texture_subdivision=ClippedTextureSubdivision::Road;}
        model_view.subdivision_width=view.viewport_width;model_view.subdivision_height=view.viewport_height;
        model_view.course_fog=&assets.fog;
        // draw_course_blocks starts at table + 16 words; scene objects use
        // the unshifted world table. This offset applies to road flares too.
        model_view.ordering_bias=16*32;
        ModelDrawStats stats;
        if(view.road_surface && std::find(visibility.geometry_blocks.begin(),visibility.geometry_blocks.end(),i)!=visibility.geometry_blocks.end()){
            const auto& source=assets.blocks[i].meshes[view.mirrored?1:0];
            stats=append_with_billboards(queue,cached_road_mesh(assets,i,view.mirrored),assets,source,view.billboards,yaw,true,model_view);
        }
        if(view.light_flares){auto flares=append_course_flares(queue,assets,assets.blocks[i].meshes[0],model_view,true);
            stats.primitives+=flares*12;stats.triangles+=flares*18;}
        return stats;
    };
    // Scene objects in the original draw order (group, then list order).
    std::vector<const RaceCourseAssets::Object*> objects;
    if(view.scene_objects)for(unsigned group=0;group<33;++group){
        if(group<32 && !(visibility.object_mask&(1u<<group)))continue;
        for(const auto& object:assets.objects[group])objects.push_back(&object);
    }
    auto scene_object=[&](const RaceCourseAssets::Object& object,ModelDrawQueue& queue)->ModelDrawStats {
        LongVector delta;
        for(unsigned j=0;j<3;++j)delta[j]=object.position[j]-view.position[j];
        const auto& lods=assets.models.at(object.model);
        auto level=select_scene_lod(lods,delta,object.size,view.focal,view.detail_width());
        if(level<0 || lods[level].mesh_index<0)return {};
        const auto mesh_index=unsigned(lods[level].mesh_index);
        const auto& source=assets.scene_meshes.at(mesh_index);
        const auto& mesh=cached_scene_mesh(assets,mesh_index);
        auto geometry_view=scene_object_model_view(object,mesh.shift,view);
        auto classification=classify_scene_object(assets,source,geometry_view,view);
        if(classification==CourseBlockVisibility::Outside)return {};
        geometry_view.course_fog=&assets.fog;geometry_view.ordering_bucket_limit=view.ordering_bucket_limit;
        geometry_view.scene_subdivision=classification==CourseBlockVisibility::Inside;
        if(classification==CourseBlockVisibility::Clipped){geometry_view.clip_planes=clip_planes;geometry_view.clipped_texture_subdivision=ClippedTextureSubdivision::Scene;}
        geometry_view.subdivision_width=view.viewport_width;geometry_view.subdivision_height=view.viewport_height;
        auto stats=append_with_billboards(queue,mesh,assets,source,view.billboards,yaw,false,geometry_view);
        if(view.light_flares){auto flares=append_course_flares(queue,assets,source,geometry_view,false);
            stats.primitives+=flares*12;stats.triangles+=flares*18;}
        return stats;
    };
    auto add=[&](const ModelDrawStats& stats){total.primitives+=stats.primitives;total.triangles+=stats.triangles;total.near_clipped+=stats.near_clipped;total.culled+=stats.culled;};
    section.emplace(ProfileSection::RoadBlocks);
    const std::size_t block_count=(view.road_surface || view.light_flares)?visibility.flare_blocks.size():0;
    const std::size_t items=block_count+objects.size();
    auto item=[&](std::size_t k,ModelDrawQueue& target)->ModelDrawStats {
        return k<block_count?road_block(visibility.flare_blocks[k],target):scene_object(*objects[k-block_count],target);
    };
    auto& pool=road_queue_pool();
    std::unique_lock pooled(pool.lock,std::try_to_lock);
    if(view.draw_distance>1 && items>16 && PrimitiveRenderer::parallel_draw()){
        // Extended draw distance multiplies the block and object count: build
        // contiguous runs of them on worker threads, then append the runs in
        // the original order so ties sort exactly as in the serial path.
        static const std::size_t threads=std::max(1u,std::thread::hardware_concurrency());
        const std::size_t chunks=std::min(items,threads*4),per=(items+chunks-1)/chunks;
        std::vector<ModelDrawQueue> local;
        auto& queues=pooled.owns_lock()?pool.queues:local;
        if(queues.size()<chunks)queues.resize(chunks);
        std::vector<ModelDrawStats> stats(chunks);
        std::vector<std::size_t> order(chunks);for(std::size_t c=0;c<chunks;++c)order[c]=c;
        std::for_each(std::execution::par,order.begin(),order.end(),[&](std::size_t c){
            queues[c].clear();
            for(std::size_t k=c*per;k<std::min(items,(c+1)*per);++k){auto s=item(k,queues[c]);
                stats[c].primitives+=s.primitives;stats[c].triangles+=s.triangles;stats[c].near_clipped+=s.near_clipped;stats[c].culled+=s.culled;}
        });
        section.emplace(ProfileSection::RoadConcat);
        for(std::size_t c=0;c<chunks;++c){queue.append_queue(std::move(queues[c]));add(stats[c]);}
    }else for(std::size_t k=0;k<items;++k)add(item(k,queue));
    return total;
}
ModelDrawStats draw_road(PrimitiveRenderer& renderer,const RaceCourseAssets& assets,const CourseView& view) {
    ModelDrawQueue queue;auto stats=append_road(queue,assets,view);queue.draw(renderer);return stats;
}
}
