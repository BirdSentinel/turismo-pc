#include "model_renderer.hpp"
#include "sky_projection.hpp"
#include "polygon_clip.hpp"
#include "model_backface.hpp"
#include "render_settings.hpp"
#include "frame_profile.hpp"
#include <algorithm>
#include <optional>
#include <cmath>
#include <limits>
#include <stdexcept>
extern "C" short k_gtmain_cos_from_sin_q12_table[];
namespace turismo {
namespace {
// x..b follow the original integer pipeline. px..pv carry the unrounded
// camera-space position and texel coordinates for the precise geometry mode;
// they ride along through subdivision and clipping without affecting any
// decision made on the integer values.
struct Vertex {double x,y,z,u,v,r,g,b;double px=0,py=0,pz=0,pu=0,pv=0;};
void lerp_precise(Vertex& out,const Vertex& a,const Vertex& b,double t) {
    out.px=a.px+(b.px-a.px)*t;out.py=a.py+(b.py-a.py)*t;out.pz=a.pz+(b.pz-a.pz)*t;
    out.pu=a.pu+(b.pu-a.pu)*t;out.pv=a.pv+(b.pv-a.pv)*t;
}
Vertex lerp(const Vertex& a,const Vertex& b,double t) {
    Vertex out{a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.z+(b.z-a.z)*t,
        a.u+(b.u-a.u)*t,a.v+(b.v-a.v)*t,a.r+(b.r-a.r)*t,a.g+(b.g-a.g)*t,a.b+(b.b-a.b)*t};
    lerp_precise(out,a,b,t);return out;
}
template<class Points> void average_precise(Vertex& out,const Points& points) {
    double x=0,y=0,z=0,u=0,v=0;
    for(const auto& p:points){x+=p.vertex.px;y+=p.vertex.py;z+=p.vertex.pz;u+=p.vertex.pu;v+=p.vertex.pv;}
    const double n=double(std::size(points));
    out.px=x/n;out.py=y/n;out.pz=z/n;out.pu=u/n;out.pv=v/n;
}
unsigned color(const Vertex& v) {
    auto byte=[](double x){return unsigned(std::clamp(std::lround(x),0l,255l));};
    return byte(v.r)|(byte(v.g)<<8)|(byte(v.b)<<16);
}
unsigned uv(const Vertex& v) {return (unsigned(std::lround(v.u))&255)|((unsigned(std::lround(v.v))&255)<<8);}
unsigned project(const Vertex& v,const ModelView& view) {
    if(view.sky_projection || view.wheel_projection || view.road_projection || view.scene_projection || view.body_projection)return project_sky_vertex(int(v.x),-int(v.y),int(v.z),view.focal,view.center_x,view.center_y).xy;
    // Clip coordinates before narrowing to the signed GPU packet fields.
    int x=std::clamp(int(std::clamp(view.center_x+v.x*view.focal/v.z,-1024.0,1023.0)),-1024,1023);
    int y=std::clamp(int(std::clamp(view.center_y-v.y*view.focal/v.z,-1024.0,1023.0)),-1024,1023);
    return (unsigned(x)&65535)|(unsigned(y)<<16);
}
std::int64_t area(unsigned a,unsigned b,unsigned c) {
    int ax=static_cast<std::int16_t>(a),ay=static_cast<std::int16_t>(a>>16);
    int bx=static_cast<std::int16_t>(b),by=static_cast<std::int16_t>(b>>16);
    int cx=static_cast<std::int16_t>(c),cy=static_cast<std::int16_t>(c>>16);
    return std::int64_t(bx-ax)*(cy-ay)-std::int64_t(by-ay)*(cx-ax);
}
}
double model_ordering_depth(double depth,const ModelView& view,double primitive_bias) {
    if(!std::isfinite(depth) || !std::isfinite(view.ordering_bias) || !std::isfinite(primitive_bias))throw std::invalid_argument("Invalid ordering depth");
    if(view.ordering_bucket_size)depth=std::clamp(std::floor(depth/view.ordering_bucket_size),0.0,double(view.ordering_bucket_limit))*view.ordering_bucket_size;
    // Original code clamps the SZ-derived bucket before applying the table
    // base and per-surface bias; those can legitimately exceed bucket 4095.
    return depth+view.ordering_bias+primitive_bias;
}
ModelDrawStats ModelDrawQueue::append(const CarModelLod& model,const ModelView& view) {
    if(view.near_z<=0 || view.focal<=0 || view.texture_page>31 || view.clut>65535)
        throw std::invalid_argument("Invalid model view");
    for(auto scale:view.vertex_scale)if(!std::isfinite(scale))throw std::invalid_argument("Invalid model scale");
    // Per-thread scratch buffers keep their capacity between calls.
    thread_local std::vector<std::array<double,3>> transformed_scratch,precise_scratch;
    auto& transformed=transformed_scratch;transformed.clear();
    auto transform=[&](const ModelVector& p)->std::array<double,3> {
        if(view.sky_projection || view.wheel_projection || view.road_projection || view.scene_projection || view.body_projection){
            // Sky RTPT consumes signed-short vertices directly. The original
            // matrix negates Y before multiplication and Q12 rounding.
            std::array<double,3> point{};
            for(unsigned row=0;row<3;++row){
                std::int64_t sum=std::int64_t(view.rotation[row*3])*p.x+std::int64_t(view.rotation[row*3+1])*p.y+std::int64_t(view.rotation[row*3+2])*p.z;
                sum+=std::int64_t(view.translation[row])*4096;
                point[row]=row==1?-double((-sum)>>12):double(sum>>12);
            }
            return point;
        }
        if(view.vertex_scale!=std::array<double,3>{1,1,1}) {
            double local[]={p.x*view.vertex_scale[0],p.y*view.vertex_scale[1],p.z*view.vertex_scale[2]};
            std::array<double,3> point{};
            for(unsigned row=0;row<3;++row) {
                point[row]=view.translation[row];
                for(unsigned col=0;col<3;++col)point[row]+=view.rotation[row*3+col]*local[col]/4096.0;
                if(!std::isfinite(point[row]) || std::abs(point[row])>2147483647.0)throw std::overflow_error("Scaled model position overflow");
            }
            return point;
        }
        auto point=rotate_long(view.rotation,{p.x,p.y,p.z});
        for(unsigned i=0;i<3;++i) {
            auto sum=std::int64_t(point[i])+view.translation[i];
            if(sum<-2147483648ll || sum>2147483647ll) throw std::overflow_error("Model translation overflow");
            point[i]=static_cast<std::int32_t>(sum);
        }
        return {double(point[0]),double(point[1]),double(point[2])};
    };
    for(auto& p:model.vertices)transformed.push_back(transform(p));
    // Precise geometry: the same affine transform without the Q12 floor and
    // (when the builder supplied it) without the normalization shifts.
    const bool precise=geometry_mode()==GeometryMode::Fixed;
    auto& precise_transformed=precise_scratch;precise_transformed.clear();
    if(precise){
        precise_transformed.reserve(model.vertices.size());
        for(auto& p:model.vertices){
            const double local[]={double(p.x)*view.vertex_scale[0],double(p.y)*view.vertex_scale[1],double(p.z)*view.vertex_scale[2]};
            std::array<double,3> point{};
            for(unsigned row=0;row<3;++row){
                if(view.has_precise){
                    point[row]=view.precise_translation[row];
                    for(unsigned col=0;col<3;++col)point[row]+=view.precise_rotation[row*3+col]*local[col];
                }else{
                    point[row]=view.translation[row];
                    for(unsigned col=0;col<3;++col)point[row]+=view.rotation[row*3+col]*local[col]/4096.0;
                }
            }
            precise_transformed.push_back(point);
        }
    }
    ModelDrawStats stats;
    // Scratch lists reused for every primitive (cleared, capacity kept):
    // a race frame appends thousands of primitives.
    thread_local std::vector<std::array<Vertex,4>> pieces;thread_local std::vector<Vertex> clipped,output;
    pieces.clear();clipped.clear();output.clear();
    for(auto& primitive:model.primitives) {
        if(primitive.group>7 || primitive.vertex_count!=((primitive.group&1)?4u:3u))
            throw std::runtime_error("Invalid native primitive");
        ++stats.primitives;
        bool textured=(primitive.group&4)!=0,gouraud=(primitive.group&2)!=0,quad=(primitive.group&1)!=0;
        if(primitive.words[0]&0x10000000) ++stats.environment_surfaces;
        // The original loads triangle vertices 2,1,0, then reverses the GTE
        // screen FIFO when emitting: the final packet order is 0,1,2.
        const unsigned tri_order[]={0,1,2},quad_order[]={0,1,3,2};
        const unsigned* order=quad?quad_order:tri_order;
        unsigned colors[4]={primitive.words[3],primitive.words[3],primitive.words[3],primitive.words[3]};
        unsigned extra=textured?7:4;
        if(gouraud) {colors[1]=primitive.words[extra];colors[2]=primitive.words[extra+(quad?2:1)];if(quad)colors[3]=primitive.words[extra+1];}
        unsigned texcoords[4]={primitive.words[4]&65535,primitive.words[5]&65535,
            quad?primitive.words[6]>>16:primitive.words[6]&65535,primitive.words[6]&65535};
        unsigned palette=(primitive.words[4]>>16)+view.clut;
        unsigned page=((primitive.words[5]>>16)&~31u)|view.texture_page;
        if(primitive.texture_override){palette=primitive.texture_clut;page=primitive.texture_page;}
        std::array<Vertex,4> vertices{};
        double depth=(primitive.words[1]>>31)?-1e30:1e30;
        for(unsigned i=0;i<primitive.vertex_count;++i) {
            auto index=primitive.vertices[order[i]];
            if(index>=transformed.size()) throw std::runtime_error("Native model vertex index");
            const auto& p=transformed[index];
            vertices[i]={double(p[0]),double(p[1]),double(p[2]),double(texcoords[i]&255),double(texcoords[i]>>8),
                double(colors[i]&255),double((colors[i]>>8)&255),double((colors[i]>>16)&255)};
            if(precise){const auto& q=precise_transformed[index];
                vertices[i].px=q[0];vertices[i].py=q[1];vertices[i].pz=q[2];vertices[i].pu=vertices[i].u;vertices[i].pv=vertices[i].v;}
            depth=(primitive.words[1]>>31)?std::max(depth,double(p[2])):std::min(depth,double(p[2]));
        }
        const bool billboard=primitive.average_depth && (view.road_projection || view.scene_projection);
        if(billboard){
            // Both billboard routines reject either RTPS/RTPT error and
            // all-left/all-top screen outcodes. They emit a direct FT4;
            // unlike ordinary surfaces, they never enter clip_poly_*.
            unsigned outside=0x80008000u;bool error=false;
            for(unsigned i=0;i<primitive.vertex_count;++i){const auto& v=vertices[i];
                auto p=project_sky_vertex(int(v.x),-int(v.y),int(v.z),view.focal,view.center_x,view.center_y);
                outside&=p.xy;error|=p.error;
            }
            if(error || outside){++stats.culled;continue;}
        }
        // Original H<1024 sky rejects FLAG.31 from any RTPT/RTPS vertex.
        if(((view.sky_projection && view.focal<1024) || view.wheel_projection) && std::any_of(vertices.begin(),vertices.begin()+primitive.vertex_count,
                [&](const auto& v){return project_sky_vertex(int(v.x),-int(v.y),int(v.z),view.focal,view.center_x,view.center_y).error;})){++stats.culled;continue;}
        bool sky_clip=false;
        if(view.sky_projection && view.focal>=1024){
            bool error=false;unsigned depth_or=0;
            int xmin=1023,xmax=-1024,ymin=1023,ymax=-1024;
            for(unsigned i=0;i<primitive.vertex_count;++i){const auto& v=vertices[i];
                auto p=project_sky_vertex(int(v.x),-int(v.y),int(v.z),view.focal,view.center_x,view.center_y);
                error|=p.error;depth_or|=unsigned(std::clamp(int(v.z),0,65535));
                int x=std::int16_t(p.xy),y=std::int16_t(p.xy>>16);
                xmin=std::min(xmin,x);xmax=std::max(xmax,x);ymin=std::min(ymin,y);ymax=std::max(ymax,y);
            }
            // sky_draw_mesh deliberately has different triangle/quad guards:
            // the SZ bitwise-OR early rejection belongs only to triangles.
            if((!quad && error && depth_or<unsigned(view.focal>>1)) || xmax<=0 || xmin>=view.subdivision_width || ymax<=0 || ymin>=view.subdivision_height){++stats.culled;continue;}
            sky_clip=error || (quad?(xmin<0 || xmax>view.subdivision_width || ymin<0 || ymax>view.subdivision_height):
                                     (xmax-xmin>1023 || ymax-ymin>511));
        }
        if(primitive.average_depth) {
            depth=0;for(unsigned i=0;i<primitive.vertex_count;++i)depth+=vertices[i].z;
            depth/=primitive.vertex_count;
            // Both billboard routines average SZ with >>2 before their
            // caller-specific OT scaling. Wheel meshes shift the sum instead
            // and must retain the fractional average until bucket selection.
            if(billboard)depth=std::floor(depth);
        }
        // Original OT/fog selection reads unsigned saturated SZ, not the
        // unrestricted matrix result. Keep the latter for geometry/clipping.
        if(view.road_projection || view.scene_projection || view.body_projection || view.sky_projection || view.wheel_projection)
            depth=std::clamp(depth,0.0,65535.0);
        if(textured && primitive.texture_area_threshold>=0){
            // Original road NCLIP magnitude (twice triangle area); quads sum
            // both halves. GTE projection saturates H/SZ to almost two even
            // for vertices crossing the near plane, before UV selection.
            unsigned xy[4]{};
            for(unsigned i=0;i<primitive.vertex_count;++i){auto v=vertices[i];
                v.z=std::max(v.z,double(view.focal)/2);xy[i]=project(v,view);
            }
            auto magnitude=quad?std::abs(area(xy[1],xy[3],xy[0]))+std::abs(area(xy[3],xy[0],xy[2])):
                std::abs(area(xy[2],xy[1],xy[0]));
            if(magnitude*view.texture_lod_scale<=primitive.texture_area_threshold){
                const auto& far=primitive.far_texture;
                unsigned coords[]={far[0]&65535,far[1]&65535,quad?far[2]>>16:far[2]&65535,far[2]&65535};
                for(unsigned i=0;i<primitive.vertex_count;++i){vertices[i].u=vertices[i].pu=coords[i]&255;vertices[i].v=vertices[i].pv=coords[i]>>8;}
                palette=far[0]>>16;page=far[1]>>16;
            }
        }
        if(primitive.course_fog && view.course_fog){
            // Original DPCS toward black, indexed before either OT bias.
            // RGB enters as channel<<4; MAC is shifted by 12, then RGB by 4.
            const auto bucket=static_cast<unsigned>(std::clamp(std::floor(depth*view.ordering_depth_scale/32),0.0,4095.0));
            const int factor=4096-(*view.course_fog)[bucket];
            for(unsigned i=0;i<primitive.vertex_count;++i){
                vertices[i].r=(int(vertices[i].r)*factor)>>12;
                vertices[i].g=(int(vertices[i].g)*factor)>>12;
                vertices[i].b=(int(vertices[i].b)*factor)>>12;
            }
        }
        depth=model_ordering_depth(depth*view.ordering_depth_scale,view,primitive.ordering_bias);
        bool original_fallback=view.backface_mode!=ModelBackface::None && std::any_of(vertices.begin(),vertices.begin()+primitive.vertex_count,
            [&](const auto& v){return project_sky_vertex(int(v.x),-int(v.y),int(v.z),view.focal,view.center_x,view.center_y).error;});
        if((primitive.words[0]&0x80000000u) && original_fallback){
            auto local=[&](unsigned i){const auto& p=model.vertices[primitive.vertices[i]];return ShortVector{p.x,p.y,p.z};};
            int facing=model_backface_value(local(0),local(1),local(2),view.backface_camera_origin);
            // Body complements, road negates, scene/shadow leave it intact.
            // In particular, a zero result differs between body and road.
            if(view.backface_mode==ModelBackface::Body && view.flip_cull)facing=~facing;
            if(view.backface_mode==ModelBackface::Road && view.flip_cull)facing=-facing;
            if(facing<0){++stats.culled;continue;}
        }
        if(!original_fallback && (primitive.words[0]&0x80000000u) && std::any_of(vertices.begin(),vertices.begin()+primitive.vertex_count,
                [&](auto& v){return v.z<view.near_z;})) {
            // The original clipped road/scene paths use a scalar triple
            // product when projection cannot provide a reliable NCLIP sign.
            // Use source vertices 0/1/2 (quad packet order swaps 2 and 3).
            const auto& a=vertices[0];const auto& b=vertices[1];const auto& c=vertices[quad?3:2];
            double facing=a.x*(b.y*c.z-b.z*c.y)+a.y*(b.z*c.x-b.x*c.z)+a.z*(b.x*c.y-b.y*c.x);
            if(view.flip_cull)facing=-facing;
            if(facing<0){++stats.culled;continue;}
        }
        if(!original_fallback && (primitive.words[0]&0x80000000u) && std::all_of(vertices.begin(),vertices.begin()+primitive.vertex_count,
                [&](auto& v){return v.z>=view.near_z;})) {
            unsigned xy[4]{};for(unsigned i=0;i<primitive.vertex_count;++i)xy[i]=project(vertices[i],view);
            auto first=quad?-area(xy[1],xy[3],xy[0]):area(xy[2],xy[1],xy[0]);
            auto second=quad?area(xy[3],xy[0],xy[2]):first;
            if(view.flip_cull){first=-first;second=-second;}
            if(first<0 && second<0){++stats.culled;continue;}
        }
        // Keep the polygon perimeter through clipping. Splitting a quad first
        // creates intersections on an artificial diagonal and changes its UVs.
        pieces.clear();
        unsigned piece_vertices=3;
        const bool direct_clipped_texture=view.clipped_texture_subdivision!=ClippedTextureSubdivision::None && !primitive.direct_environment &&
            (view.clipped_texture_subdivision!=ClippedTextureSubdivision::Road || primitive.texture_area_threshold>=0) &&
            !primitive.average_depth && (primitive.group==4 || primitive.group==5);
        const bool subdivide_surface=!primitive.direct_environment && !primitive.average_depth &&
            (view.model_subdivision || view.scene_subdivision || (view.road_subdivision && primitive.texture_area_threshold>=0));
        if(direct_clipped_texture){
            // The clipped model/scene/road FT3/FT4 loops do not call clip_poly_*.
            // They split in model coordinates, reject shared screen outcodes,
            // and keep splitting projection errors until depth five. A child
            // that still fails projection there emits no packet.
            struct Point {ModelVector local;Vertex vertex;unsigned xy,flags;};
            auto make_point=[&](ModelVector local,Vertex vertex,bool root=false){
                auto p=project_sky_vertex(int(vertex.x),-int(vertex.y),int(vertex.z),view.focal,view.center_x,view.center_y);
                int x=static_cast<std::int16_t>(p.xy),y=static_cast<std::int16_t>(p.xy>>16);
                int z=int(std::clamp(vertex.z,root?-32768.0:0.0,root?32767.0:65535.0));
                unsigned flags=(z<view.near_z?1u:0u)|(x<0?2u:0u)|(x>view.subdivision_width?4u:0u)|
                    (y<0?8u:0u)|(y>view.subdivision_height?16u:0u)|(p.error?32u:0u);
                return Point{local,vertex,p.xy,flags};
            };
            auto average=[&](std::span<const Point> points){
                int x=0,y=0,z=0,u=0,v=0;for(auto& p:points){x+=p.local.x;y+=p.local.y;z+=p.local.z;u+=int(p.vertex.u);v+=int(p.vertex.v);}
                unsigned shift=points.size()==4?2:1;
                ModelVector local{std::int16_t(x>>shift),std::int16_t(y>>shift),std::int16_t(z>>shift),0};
                auto transformed=transform(local);auto vertex=points[0].vertex;
                vertex.x=transformed[0];vertex.y=transformed[1];vertex.z=transformed[2];vertex.u=u>>shift;vertex.v=v>>shift;
                // Exact centroid: keeps T-junction vertices on the parent edge.
                average_precise(vertex,points);
                return make_point(local,vertex);
            };
            auto emit_quad=[&](const Point& a,const Point& b,const Point& c,const Point& d){
                pieces.push_back({a.vertex,b.vertex,c.vertex});pieces.push_back({b.vertex,c.vertex,d.vertex});
            };
            std::array<Point,4> root{};unsigned mask=31,errors=0;int zmin=0,zmax=0;
            int xmin=1023,xmax=-1024,ymin=1023,ymax=-1024;
            for(unsigned i=0;i<primitive.vertex_count;++i){
                unsigned index=quad?quad_order[i]:i;
                root[i]=make_point(model.vertices[primitive.vertices[i]],vertices[index],true);
                mask&=root[i].flags;errors|=root[i].flags;
                int z=int(std::clamp(root[i].vertex.z,-32768.0,32767.0));zmin=std::min(zmin,z);zmax=std::max(zmax,z);
                int x=static_cast<std::int16_t>(root[i].xy),y=static_cast<std::int16_t>(root[i].xy>>16);
                xmin=std::min(xmin,x);xmax=std::max(xmax,x);ymin=std::min(ymin,y);ymax=std::max(ymax,y);
            }
            auto extent=quad?std::abs(area(root[1].xy,root[2].xy,root[0].xy))+std::abs(area(root[2].xy,root[0].xy,root[3].xy)):
                std::abs(area(root[2].xy,root[1].xy,root[0].xy));
            // scene_mesh_draw_clipped starts quads at 2048. Body and road
            // routines start at 1568; all three start triangles at 800.
            int entry_threshold=quad?(view.clipped_texture_subdivision==ClippedTextureSubdivision::Scene?2048:1568):800;
            bool split=(errors&32) || xmax-xmin>1023 || ymax-ymin>511 || extent>=entry_threshold;
            if(mask || xmax<=0 || xmin>=view.subdivision_width || ymax<=0 || ymin>=view.subdivision_height ||
                (split && zmax-((zmax-zmin)>>6)<view.near_z)){++stats.culled;continue;}
            if(!split){
                if(quad)emit_quad(root[0],root[1],root[3],root[2]);
                else pieces.push_back({root[0].vertex,root[1].vertex,root[2].vertex});
            }else if(!quad){
                auto subdivide=[&](auto&& self,const std::array<Point,3>& p,unsigned level)->void{
                    std::array<Point,3> m;for(unsigned i=0;i<3;++i){std::array<Point,2> edge{p[i],p[(i+1)%3]};m[i]=average(edge);}
                    for(int i=2;i>=0;--i){unsigned prev=(i+2)%3;
                        if(!((p[i].flags|m[prev].flags|p[prev].flags)&32) && area(p[i].xy,m[prev].xy,p[prev].xy))
                            pieces.push_back({p[i].vertex,m[prev].vertex,p[prev].vertex});
                    }
                    for(int i=3;i>=0;--i){std::array<Point,3> child=i==3?m:std::array<Point,3>{p[i],m[i],m[(i+2)%3]};
                        if((child[0].flags&child[1].flags&child[2].flags)&31)continue;
                        bool error=(child[0].flags|child[1].flags|child[2].flags)&32;
                        auto magnitude=std::abs(area(child[1].xy,child[0].xy,child[2].xy));
                        if(level<5 && (error || magnitude>1152))self(self,child,level+1);
                        else if(!error)pieces.push_back({child[1].vertex,child[0].vertex,child[2].vertex});
                    }
                };
                subdivide(subdivide,std::array<Point,3>{root[0],root[1],root[2]},0);
            }else{
                auto subdivide=[&](auto&& self,const std::array<Point,4>& p,unsigned level)->void{
                    auto center=average(p);std::array<Point,4> m;
                    for(unsigned i=0;i<4;++i){std::array<Point,2> edge{p[i],p[(i+1)&3]};m[i]=average(edge);}
                    for(unsigned i=0;i<4;++i){unsigned next=(i+1)&3;
                        if(!((p[i].flags|p[next].flags|m[i].flags)&32) && area(p[i].xy,p[next].xy,m[i].xy))
                            pieces.push_back({p[i].vertex,p[next].vertex,m[i].vertex});
                    }
                    for(int i=3;i>=0;--i){unsigned prev=(i+3)&3;
                        std::array<Point,4> child=(i&1)?std::array<Point,4>{m[prev],p[i],m[i],center}:
                            std::array<Point,4>{p[i],m[i],center,m[prev]};
                        if((child[0].flags&child[1].flags&child[2].flags&child[3].flags)&31)continue;
                        bool error=(child[0].flags|child[1].flags|child[2].flags|child[3].flags)&32;
                        auto magnitude=std::abs(area(child[1].xy,child[0].xy,child[2].xy)-area(child[3].xy,child[0].xy,child[2].xy));
                        if(level<5 && (error || magnitude>2048))self(self,child,level+1);
                        else if(!error)emit_quad(child[1],child[0],child[2],child[3]);
                    }
                };
                subdivide(subdivide,root,0);
            }
        }else if(subdivide_surface && primitive.group==4 &&
            std::all_of(vertices.begin(),vertices.begin()+3,[&](auto& v){return v.z>=view.near_z;}) &&
            std::abs(area(project(vertices[0],view),project(vertices[1],view),project(vertices[2],view)))>=800){
            struct Point {ModelVector local;Vertex vertex;};
            auto midpoint=[&](const Point& a,const Point& b){
                ModelVector local{std::int16_t((int(a.local.x)+b.local.x)>>1),std::int16_t((int(a.local.y)+b.local.y)>>1),std::int16_t((int(a.local.z)+b.local.z)>>1),0};
                auto p=transform(local);auto v=lerp(a.vertex,b.vertex,0.5);
                v.x=p[0];v.y=p[1];v.z=p[2];v.u=std::floor(v.u);v.v=std::floor(v.v);
                return Point{local,v};
            };
            auto magnitude=[&](const Point& a,const Point& b,const Point& c){return std::abs(area(project(a.vertex,view),project(b.vertex,view),project(c.vertex,view)));};
            auto subdivide=[&](auto&& self,const std::array<Point,3>& p,unsigned level)->void{
                std::array<Point,3> m{midpoint(p[0],p[1]),midpoint(p[1],p[2]),midpoint(p[2],p[0])};
                // Original tri_top emits nonzero edge fillers first, then
                // visits the central triangle and corners 2,1,0. Rounding
                // local midpoints can make those edge fillers non-degenerate.
                for(int i=2;i>=0;--i){auto prev=(i+2)%3;if(magnitude(p[i],m[prev],p[prev]))pieces.push_back({p[i].vertex,m[prev].vertex,p[prev].vertex});}
                for(int i=3;i>=0;--i){std::array<Point,3> child=i==3?m:std::array<Point,3>{p[i],m[i],m[(i+2)%3]};
                    if(level<5 && magnitude(child[1],child[0],child[2])>=1152)self(self,child,level+1);
                    else pieces.push_back({child[1].vertex,child[0].vertex,child[2].vertex});
                }
            };
            std::array<Point,3> root;for(unsigned i=0;i<3;++i)root[i]={model.vertices[primitive.vertices[i]],vertices[i]};
            subdivide(subdivide,root,0);
        }else if(subdivide_surface && primitive.group==5 &&
            std::all_of(vertices.begin(),vertices.end(),[&](auto& v){return v.z>=view.near_z;}) &&
            std::abs(area(project(vertices[1],view),project(vertices[3],view),project(vertices[0],view)))+
            std::abs(area(project(vertices[3],view),project(vertices[0],view),project(vertices[2],view)))>=1568){
            struct Point {ModelVector local;Vertex vertex;};
            auto average=[&](std::span<const Point> points){
                int x=0,y=0,z=0;double u=0,v=0;for(auto& p:points){x+=p.local.x;y+=p.local.y;z+=p.local.z;u+=p.vertex.u;v+=p.vertex.v;}
                unsigned shift=points.size()==4?2:1;
                ModelVector local{std::int16_t(x>>shift),std::int16_t(y>>shift),std::int16_t(z>>shift),0};
                auto p=transform(local);auto vertex=points[0].vertex;vertex.x=p[0];vertex.y=p[1];vertex.z=p[2];
                vertex.u=std::floor(u/points.size());vertex.v=std::floor(v/points.size());
                average_precise(vertex,points);return Point{local,vertex};
            };
            auto signed_area=[&](const Point& a,const Point& b,const Point& c){return area(project(a.vertex,view),project(b.vertex,view),project(c.vertex,view));};
            auto emit_quad=[&](const Point& a,const Point& b,const Point& c,const Point& d){
                pieces.push_back({a.vertex,b.vertex,c.vertex});pieces.push_back({b.vertex,c.vertex,d.vertex});
            };
            auto subdivide=[&](auto&& self,const std::array<Point,4>& p,unsigned level,bool fast)->void{
                auto center=average(p);std::array<Point,4> m;
                for(unsigned i=0;i<4;++i){std::array<Point,2> edge{p[i],p[(i+1)&3]};m[i]=average(edge);}
                if(fast){
                    // Original 1568..3135 fast path: six FT4 packets, including
                    // the edge-fill triangles packed into the first/third/etc.
                    emit_quad(p[1],m[0],p[0],m[3]);emit_quad(p[1],m[0],center,m[3]);
                    emit_quad(p[2],m[1],p[1],center);emit_quad(p[3],m[2],p[2],m[1]);
                    emit_quad(p[3],m[2],center,m[1]);emit_quad(p[0],m[3],p[3],center);return;
                }
                for(unsigned i=0;i<4;++i)if(signed_area(p[i],p[(i+1)&3],m[i]))pieces.push_back({p[i].vertex,p[(i+1)&3].vertex,m[i].vertex});
                for(int i=3;i>=0;--i){auto prev=(i+3)&3;
                    std::array<Point,4> child=(i&1)?std::array<Point,4>{m[prev],p[i],m[i],center}:
                        std::array<Point,4>{p[i],m[i],center,m[prev]};
                    auto extent=std::abs(signed_area(child[1],child[0],child[2])-signed_area(child[3],child[0],child[2]));
                    if(level<5 && extent>=2048)self(self,child,level+1,false);
                    else emit_quad(child[1],child[0],child[2],child[3]);
                }
            };
            std::array<Point,4> root;const unsigned perimeter[]={0,1,3,2};
            for(unsigned i=0;i<4;++i)root[i]={model.vertices[primitive.vertices[i]],vertices[perimeter[i]]};
            auto extent=std::abs(signed_area(root[1],root[2],root[0]))+std::abs(signed_area(root[2],root[0],root[3]));
            // The original clipped-block routine always uses the recursive
            // path; its six-packet shortcut exists only in course_block_draw.
            subdivide(subdivide,root,0,extent<3136 && !view.road_clipped && !view.model_subdivision);
        }else if(quad){pieces.push_back({vertices[0],vertices[1],vertices[3],vertices[2]});piece_vertices=4;}
        else pieces.push_back({vertices[0],vertices[1],vertices[2]});
        Job chain{depth,std::uint32_t(words_.size()),0,std::uint32_t(sizes_.size()),0,std::uint32_t(precise_.size())};
        for(const auto& piece:pieces) {
            auto input=piece;clipped.clear();
            // Direct packets use SZ (unsigned 16-bit) depth. Only the
            // clipping routine saves IR coordinates as signed shorts.
            const bool fixed_clip=sky_clip || (!direct_clipped_texture && (view.road_projection || view.scene_projection || view.body_projection) && !primitive.average_depth &&
                (view.road_clipped || std::any_of(view.clip_planes.begin(),view.clip_planes.end(),
                    [](const auto& plane){return plane!=ShortVector{};}) ||
                 std::any_of(input.begin(),input.begin()+piece_vertices,[&](const auto& v){return v.z<view.near_z;})));
            if(fixed_clip)for(auto& v:input){
                v.x=std::clamp(v.x,-32768.0,32767.0);
                v.y=-std::clamp(-v.y,-32768.0,32767.0);
                v.z=std::clamp(v.z,-32768.0,32767.0);
                // Every clip_poly_ft/gt caller stores Q7 texel centres. The
                // separate recursive FT3/FT4 path above keeps byte UVs.
                if(textured){v.u=int(v.u)*128+64;v.v=int(v.v)*128+64;}
            }
            auto intersection_integer=[&](const Vertex& a,const Vertex& b,double da,double db,int near_override)->Vertex{
                if(!fixed_clip)return lerp(a,b,da/(da-db));
                const auto& inside=da>=0?a:b;const auto& outside=da>=0?b:a;
                int di=static_cast<std::int16_t>(int(da>=0?da:db));
                int dout=static_cast<std::int16_t>(int(da>=0?db:da));
                int weight=polygon_clip_weight(di,dout);
                auto result=lerp(a,b,da/(da-db));
                result.x=polygon_clip_mix(int(inside.x),int(outside.x),weight);
                // The original clipping matrices operate in downward Y.
                result.y=-polygon_clip_mix(-int(inside.y),-int(outside.y),weight);
                result.z=polygon_clip_mix(int(inside.z),int(outside.z),weight);
                if(near_override)result.z=near_override;
                result.u=polygon_clip_mix(int(inside.u),int(outside.u),weight);
                result.v=polygon_clip_mix(int(inside.v),int(outside.v),weight);
                if(gouraud){
                    result.r=polygon_clip_color(int(inside.r),int(outside.r),view.focal,int(result.z));
                    result.g=polygon_clip_color(int(inside.g),int(outside.g),view.focal,int(result.z));
                    result.b=polygon_clip_color(int(inside.b),int(outside.b),view.focal,int(result.z));
                }
                return result;
            };
            // The precise attributes are cut with their own plane distances
            // (pda/pdb), so the new vertex lies exactly on the precise edge.
            auto intersection=[&](const Vertex& a,const Vertex& b,double da,double db,double pda,double pdb,int near_override=0){
                auto result=intersection_integer(a,b,da,db,near_override);
                if(precise){
                    double t=pda!=pdb?pda/(pda-pdb):0.5;
                    lerp_precise(result,a,b,std::clamp(t,0.0,1.0));
                }
                return result;
            };
            bool crosses=false;
            for(unsigned k=0;k<piece_vertices;++k) {
                const auto& a=input[k];const auto& b=input[(k+1)%piece_vertices];
                bool inside=direct_clipped_texture || billboard || (view.sky_projection && !sky_clip) || view.wheel_projection || a.z>=view.near_z,next=direct_clipped_texture || billboard || (view.sky_projection && !sky_clip) || view.wheel_projection || b.z>=view.near_z;
                if(inside) clipped.push_back(a);else crosses=true;
                // clip_poly_* skips a crossing when its inside endpoint is
                // already on the plane; emitting it again creates zero-area
                // packets and changes the front/back triangulation.
                if(inside!=next && (inside?a.z:b.z)>view.near_z){
                    auto crossing=intersection(a,b,a.z-view.near_z,b.z-view.near_z,a.pz-view.near_z,b.pz-view.near_z,view.near_z);
                    crossing.z=view.near_z; // original near-plane SH override
                    if(precise)crossing.pz=std::max(crossing.pz,double(view.near_z));
                    clipped.push_back(crossing);
                }
            }
            if(crosses) ++stats.near_clipped;
            // clip_poly_* applies the near plane followed by the four camera
            // side planes, carrying position, UV and color through each cut.
            // Billboard quads use the original direct packet path instead.
            if(!direct_clipped_texture && !primitive.average_depth && (!view.sky_projection || sky_clip) && !view.wheel_projection)for(const auto& plane:view.clip_planes){
                if(plane==ShortVector{} || clipped.size()<3)continue;
                auto distance=[&](const Vertex& v){
                    double dot=plane[0]*v.x+plane[1]*v.y+plane[2]*v.z;
                    return fixed_clip?double(std::clamp<std::int64_t>(std::int64_t(dot)>>12,-32768,32767)):dot;
                };
                // clip_poly_* snapshots the original outcode union (offset
                // 186) before clipping. New intersections do not add planes
                // to that mask, even if integer rounding crosses a boundary.
                if(fixed_clip && std::none_of(input.begin(),input.begin()+piece_vertices,
                        [&](const auto& v){return distance(v)<0;}))continue;
                bool any_inside=false,any_outside=false;
                for(const auto& v:clipped){if(distance(v)>=0)any_inside=true;else any_outside=true;}
                if(!any_outside)continue;
                if(!any_inside){clipped.clear();break;}
                output.clear();
                for(unsigned i=0;i<clipped.size();++i){const auto& a=clipped[i];const auto& b=clipped[(i+1)%clipped.size()];
                    double da=distance(a),db=distance(b);bool inside=da>=0,next=db>=0;
                    if(inside)output.push_back(a);
                    if(inside!=next && (inside?da:db)>0){
                        auto precise_distance=[&](const Vertex& v){return plane[0]*v.px+plane[1]*v.py+plane[2]*v.pz;};
                        output.push_back(intersection(a,b,da,db,precise_distance(a),precise_distance(b)));
                    }
                }
                clipped.swap(output);
            }
            if(fixed_clip && textured)for(auto& v:clipped){v.u=int(v.u)>>7;v.v=int(v.v)>>7;}
            // Original clip_poly_* consumes the front and back of the clipped
            // list, emitting (front,next,last,previous-last) quads then a final
            // triangle. Preserve that diagonal rather than using a fan.
            auto emit=[&](unsigned a,unsigned b,unsigned c){
                const Vertex* v[]={&clipped[a],&clipped[b],&clipped[c]};
                std::array<std::uint32_t,9> packet;unsigned words=0;
                unsigned code=0x20000000u|(textured?0x04000000u:0)|(gouraud?0x10000000u:0)|(primitive.words[3]&0x03000000u);
                for(unsigned k=0;k<3;++k) {
                    // Retain flat versus Gouraud shading: the distinction
                    // controls dithering even when all vertex colors agree.
                    if(k==0 || gouraud)packet[words++]=(color(*v[k])|(k==0?code:0));
                    packet[words++]=(project(*v[k],view));
                    if(textured) packet[words++]=(uv(*v[k])|(k==0?(palette&65535)<<16:k==1?(page&65535)<<16:0));
                }
                if(precise){
                    // Project the unrounded position. A vertex the original
                    // path saturated (behind/at the eye, outside the signed
                    // GPU range, sky H>=2SZ) keeps the integer triangle: the
                    // precise result would not describe the same primitive.
                    std::array<PreciseVertex,3> out{};bool usable=true;
                    for(unsigned k=0;k<3 && usable;++k){
                        const auto& p=*v[k];
                        if(!(p.pz>=1.0)){usable=false;break;}
                        const double sx=view.center_x+p.px*view.focal/p.pz,sy=view.center_y-p.py*view.focal/p.pz;
                        const unsigned xy=project(p,view);
                        const int ix=static_cast<std::int16_t>(xy),iy=static_cast<std::int16_t>(xy>>16);
                        if(!(sx>=-1024 && sx<=1023 && sy>=-1024 && sy<=1023) || std::abs(sx-ix)>8 || std::abs(sy-iy)>8){usable=false;break;}
                        out[k]={sx,sy,1.0/p.pz,p.pu,p.pv};
                    }
                    if(!usable)out[0].x=std::numeric_limits<double>::quiet_NaN();
                    precise_.insert(precise_.end(),out.begin(),out.end());
                }
                // One source primitive is one OT entry. Its internal GPU
                // triangles/clipping packets retain forward order even though
                // separate primitives at equal depth are prepended.
                sizes_.push_back(static_cast<unsigned>(words));
                words_.insert(words_.end(),packet.begin(),packet.begin()+words);
                ++stats.triangles;
            };
            if(clipped.size()>=3)for(unsigned front=0,back=unsigned(clipped.size())-1;front+1<back;++front,--back){
                emit(front,front+1,back);
                if(front+2<back)emit(front+1,back,back-1);
            }
        }
        chain.word_count=std::uint32_t(words_.size())-chain.word_begin;
        if(chain.word_count){chain.size_count=std::uint32_t(sizes_.size())-chain.size_begin;chain.precise_count=std::uint32_t(precise_.size())-chain.precise_begin;jobs_.push_back(chain);}
    }
    return stats;
}
void ModelDrawQueue::append_light_flare(int x,int y,int radius,int facing,std::uint32_t rgb,double depth,int focal) {
    if(radius<0 || radius>32767 || facing<0 || facing>4096 || x< -1024 || x>1023 || y< -1024 || y>1023 || focal<=0 || focal>65535 || !std::isfinite(depth))throw std::invalid_argument("Invalid projected course light");
    // Native packet geometry of draw_course_light_flares/draw_object_light_flares.
    // The source uses its cosine lookup as a rotation of the six-point star.
    int sine=k_gtmain_cos_from_sin_q12_table[facing];
    int r=int(std::int64_t(radius)*((facing+4096)>>1)>>12),h=r>>1,k=int(std::int64_t(r)*3547>>12);
    int inner=std::max(r>>7,1),inner_k=std::max(k>>7,1),inner_h=inner>>1;
    std::array<std::array<int,2>,6> outer={{{0,r},{k,h},{k,-h},{0,-r},{-k,-h},{-k,h}}};
    std::array<std::array<int,2>,6> core={{{-inner_h,inner_k},{inner_h,inner_k},{inner,0},{inner_h,-inner_k},{-inner_h,-inner_k},{-inner,0}}};
    auto xy=[](int a,int b){return (unsigned(std::clamp(a,-1024,1023))&65535)|(unsigned(std::clamp(b,-1024,1023))<<16);};
    auto rotate=[&](const std::array<int,2>& p){
        int dx=int((std::int64_t(p[0])*facing-std::int64_t(p[1])*sine)>>12);
        int dy=int((std::int64_t(p[0])*sine+std::int64_t(p[1])*facing)>>12);
        // Both original flare routines set TRZ=H and run RTPT with the
        // projected centre in OFX/OFY. UNR(H,H) is not always exactly 1.0.
        // Saturated coordinates are still emitted; these RTPT flags are ignored.
        return project_sky_vertex(dx,dy,focal,focal,x,y).xy;
    };
    auto fade=[&](unsigned factor){unsigned result=0;for(unsigned shift=0;shift<24;shift+=8)result|=((((rgb>>shift)&255)*factor)>>12)<<shift;return result;};
    auto middle=fade(4096-1638),half=fade(2048);rgb&=0xffffff;
    const auto word_begin=std::uint32_t(words_.size()),size_begin=std::uint32_t(sizes_.size());
    auto& packet=words_;packet.push_back(0xe1000220u); // additive blend, original dither
    for(unsigned i=0;i<6;++i){unsigned next=(i+1)%6;
        packet.insert(packet.end(),{0x3b000000u|rgb,xy(x,y),middle,rotate(core[next]),middle,rotate(core[i]),0,rotate(outer[i])});
    }
    for(unsigned i=0;i<6;++i){unsigned next=(i+1)%6;
        packet.insert(packet.end(),{0x33000000u|half,rotate(core[next]),0,rotate(outer[i]),0,rotate(outer[next])});
    }
    sizes_.insert(sizes_.end(),{1,8,8,8,8,8,8,6,6,6,6,6,6});
    jobs_.push_back({depth,word_begin,std::uint32_t(words_.size())-word_begin,size_begin,13,std::uint32_t(precise_.size()),0});
}
void ModelDrawQueue::append_queue(ModelDrawQueue&& other) {
    const auto words=std::uint32_t(words_.size()),sizes=std::uint32_t(sizes_.size()),precise=std::uint32_t(precise_.size());
    jobs_.reserve(jobs_.size()+other.jobs_.size());
    for(auto job:other.jobs_){job.word_begin+=words;job.size_begin+=sizes;job.precise_begin+=precise;jobs_.push_back(job);}
    words_.insert(words_.end(),other.words_.begin(),other.words_.end());
    sizes_.insert(sizes_.end(),other.sizes_.begin(),other.sizes_.end());
    precise_.insert(precise_.end(),other.precise_.begin(),other.precise_.end());
    other.clear();
}
void ModelDrawQueue::clear() {
    jobs_.clear();words_.clear();sizes_.clear();precise_.clear();
}
void ModelDrawQueue::draw(PrimitiveRenderer& renderer) {
    // Original ordering tables prepend. Reverse first to preserve that order
    // for equal depths, then sort back to front without changing ties.
    std::optional<ProfileScope> section(std::in_place,ProfileSection::DrawSort);
    frame_profile_count(ProfileSection::CountJobs,jobs_.size());
    std::reverse(jobs_.begin(),jobs_.end());
    std::stable_sort(jobs_.begin(),jobs_.end(),[](const Job& a,const Job& b){return a.depth>b.depth;});
    section.emplace(ProfileSection::DrawSubmit);
    const std::span<const std::uint32_t> words(words_);
    const std::span<const PreciseVertex> precise_vertices(precise_);
    thread_local std::vector<PrimitiveRenderer::BatchItem> items;items.clear();items.reserve(sizes_.size()+jobs_.size());
    for(const auto& job:jobs_) {
        auto packet=words.subspan(job.word_begin,job.word_count);
        if(!job.size_count){items.push_back({packet,{}});continue;}
        const bool precise=job.precise_count==job.size_count*3;
        std::size_t offset=0;
        for(std::uint32_t index=0;index<job.size_count;++index){
            const auto size=sizes_[job.size_begin+index];
            auto primitive=packet.subspan(offset,size);
            if(precise && std::isfinite(precise_[job.precise_begin+index*3].x))items.push_back({primitive,precise_vertices.subspan(job.precise_begin+index*3,3)});
            else items.push_back({primitive,{}});
            offset+=size;
        }
    }
    frame_profile_count(ProfileSection::CountPrimitives,items.size());
    renderer.submit_batch(items);
    clear();
}
ModelDrawStats draw_model_body(PrimitiveRenderer& renderer,const CarModelLod& model,const ModelView& view) {
    ModelDrawQueue queue;auto stats=queue.append(model,view);queue.draw(renderer);return stats;
}
}
