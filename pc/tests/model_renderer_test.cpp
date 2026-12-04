#include "model_renderer.hpp"
#include "wheel_geometry.hpp"
#include "showroom.hpp"
#include "environment_map.hpp"
#include "platform.hpp"
#include "model_backface.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* message){if(!value)throw std::runtime_error(message);}
int main(int argc,char** argv) {
    try {
        check(argc>=2,"Need data path");ArcadeCars cars(argv[1]);
        {
            // Scene/road/body routines read SZ for ordering, even when the
            // matrix result exceeds 65535. Geometry still uses that result.
            for(unsigned caller=0;caller<3;++caller)for(unsigned group=0;group<8;++group)
                for(bool maximum:{false,true})for(bool crossing:{false,true}){
                CarModelLod mesh;mesh.vertices={{-10000,-10000,6000,0},{10000,-10000,6000,0},{10000,10000,6000,0},{-10000,10000,6000,0}};
                if(crossing)mesh.vertices[0].z=5000;
                ModelPrimitive p;p.group=group;p.vertex_count=(group&1)?4:3;p.vertices={0,1,2,3};
                p.words[1]=maximum?0x80000000u:0;p.words[3]=0x808080;
                const unsigned extra=(group&4)?7:4;p.words[extra]=p.words[extra+1]=p.words[extra+2]=0x808080;
                p.texture_override=true;p.texture_page=0x11a;p.course_fog=true;mesh.primitives={p};
                ModelView view;view.focal=512;view.center_x=view.center_y=160;view.translation[2]=60000;
                view.scene_projection=caller==0;view.road_projection=caller==1;view.body_projection=caller==2;
                view.ordering_bucket_size=32;
                const int selected=(crossing && !maximum)?65000:65535;
                std::array<std::uint16_t,4192> fog;fog.fill(4096);fog[selected/32]=2048;view.course_fog=&fog;
                const std::uint16_t grey=0x4210;PrimitiveRenderer shaded;shaded.upload(640,256,1,1,{&grey,1});
                draw_model_body(shaded,mesh,view);
                check(shaded.pixel(170,160)==0x2108,"Native surface fog used unsaturated matrix depth");
                view.course_fog=nullptr;
                CarModelLod other;other.vertices={{-10000,-10000,short(selected-60000),0},{10000,-10000,short(selected-60000),0},{10000,10000,short(selected-60000),0},{-10000,10000,short(selected-60000),0}};
                ModelPrimitive flat;flat.group=1;flat.vertex_count=4;flat.vertices={0,1,2,3};flat.words[3]=0xff;other.primitives={flat};
                ModelDrawQueue queue;queue.append(mesh,view);queue.append(other,view);
                PrimitiveRenderer ordered;ordered.upload(640,256,1,1,{&grey,1});queue.draw(ordered);
                check(ordered.pixel(170,160)==0x4210,"Native surface OT used unsaturated matrix depth");
            }
        }
        {
            // Original billboard SZ average is truncated before OT/fog
            // scaling; wheel_mesh_render instead shifts the full SZ sum.
            for(unsigned caller=0;caller<3;++caller)for(short remainder:{1,2,3}){
                CarModelLod mesh;mesh.vertices={{-8,-8,100,0},{8,-8,100,0},{8,8,100,0},{-8,8,short(100+remainder),0}};
                ModelPrimitive p;p.group=5;p.vertex_count=4;p.vertices={0,1,2,3};p.average_depth=true;
                p.words[3]=0x2c808080;p.texture_override=true;p.texture_page=0x11a;p.course_fog=true;mesh.primitives={p};
                ModelView view;view.focal=100;view.near_z=51;view.center_x=view.center_y=32;
                view.scene_projection=caller==0;view.road_projection=caller==1;view.wheel_projection=caller==2;
                view.ordering_depth_scale=128;view.ordering_bucket_size=32;
                std::array<std::uint16_t,4192> fog;fog.fill(4096);fog[400]=0;view.course_fog=&fog;
                const std::uint16_t white=0x7fff;
                PrimitiveRenderer shaded;shaded.upload(640,256,1,1,{&white,1});
                draw_model_body(shaded,mesh,view);
                check(shaded.pixel(32,32)==(caller==2?0:0x7fff),"Billboard/wheel average truncation selected wrong fog bucket");
                view.course_fog=nullptr;
                CarModelLod foreground;foreground.vertices={{-8,-8,100,0},{8,-8,100,0},{8,8,100,0},{-8,8,100,0}};
                ModelPrimitive flat;flat.group=1;flat.vertex_count=4;flat.vertices={0,1,2,3};flat.words[3]=0x280000ff;foreground.primitives={flat};
                ModelDrawQueue queue;queue.append(mesh,view);queue.append(foreground,view);
                PrimitiveRenderer ordered;ordered.upload(640,256,1,1,{&white,1});queue.draw(ordered);
                check(ordered.pixel(32,32)==(caller==2?31:0x7fff),"Billboard/wheel average truncation changed OT tie order");
            }
        }
        {
            for(bool road:{false,true}){
                CarModelLod mesh;ModelPrimitive face;face.group=5;face.vertex_count=4;
                face.vertices={0,1,2,3};face.average_depth=true;face.words[3]=0x2d808080u;mesh.primitives={face};
                ModelView view;view.focal=100;view.near_z=51;view.road_projection=road;view.scene_projection=!road;
                for(unsigned corner=0;corner<4;++corner)for(int z:{0,50,51,100}){
                    mesh.vertices={{-8,-8,100,0},{8,-8,100,0},{8,8,100,0},{-8,8,100,0}};mesh.vertices[corner].z=short(z);
                    PrimitiveRenderer gpu;auto stats=draw_model_body(gpu,mesh,view);
                    check(stats.culled==(z<=50?1u:0u) && stats.triangles==(z<=50?0u:2u) && stats.near_clipped==0,"Billboard projection error was clipped instead of rejected");
                }
                // Every corner passes projection; the billboard path ignores
                // generic near/side clipping and submits the original FT4.
                view.near_z=200;view.clip_planes[0]={0,0,-4096};
                PrimitiveRenderer direct;check(draw_model_body(direct,mesh,view).triangles==2,"Billboard unexpectedly entered surface clipping");
                view.translation={40000,0,0};PrimitiveRenderer overflow;
                check(draw_model_body(overflow,mesh,view).culled==1,"Billboard ignored IR/screen overflow");
                view.translation={-400,0,0};PrimitiveRenderer left;
                check(draw_model_body(left,mesh,view).culled==1,"Billboard all-left screen outcode ignored");
                view.translation={0,400,0};PrimitiveRenderer top;
                check(draw_model_body(top,mesh,view).culled==1,"Billboard all-top screen outcode ignored");
            }
        }
        {
            // Original clip_poly_ft/gt callers interpolate Q7 texel centres.
            // For a near crossing from z=500 to z=1024 at near=513, UV 0..200
            // produces 5 (premature integer-UV interpolation produces 4).
            // Explicit packets also retain downward-Y rounding and the
            // original front/back triangulation of clipped quads.
            auto xy=[](unsigned x,unsigned y){return x|(y<<16);};
            std::vector<std::uint16_t> texture(256*256);
            for(unsigned y=0;y<256;++y)for(unsigned x=0;x<256;++x)
                texture[y*256+x]=std::uint16_t(0x8000|((x+y)%31+1)|(((x*7+y*11)%32)<<5));
            for(unsigned caller=0;caller<3;++caller)for(unsigned group=4;group<8;++group)for(unsigned axis=0;axis<2;++axis){
                if(caller && group<6)continue; // FT overlays are body environment geometry.
                const bool quad=group&1;
                auto uv=[&](unsigned n){return n<<(axis*8);};
                CarModelLod mesh;mesh.vertices={{-8,-8,500,0},{8,-8,1024,0},{8,8,1024,0},{-8,8,1024,0}};
                ModelPrimitive p;p.group=group;p.vertex_count=quad?4:3;p.vertices={0,1,2,3};
                p.words[3]=((0x21u+group*4u)<<24)|0x808080u;
                p.words[4]=0;p.words[5]=uv(200);p.words[6]=quad?(uv(200)<<16)|uv(200):uv(200);
                p.words[7]=p.words[8]=p.words[9]=0x808080u;
                p.texture_override=true;p.texture_page=0x11a;p.direct_environment=group<6;mesh.primitives={p};
                ModelView view;view.focal=1024;view.near_z=513;view.center_x=view.center_y=32;
                view.body_projection=caller==0;view.scene_projection=caller==1;view.road_projection=caller==2;
                view.clipped_texture_subdivision=caller==0?ClippedTextureSubdivision::Body:caller==1?ClippedTextureSubdivision::Scene:ClippedTextureSubdivision::Road;
                PrimitiveRenderer actual,expected;actual.upload(640,256,256,256,texture);expected.upload(640,256,256,256,texture);
                auto stats=draw_model_body(actual,mesh,view);
                const std::uint32_t reference_quad[]={0x2d808080u,xy(16,47),uv(5),xy(40,40),0x011a0000u|uv(200),xy(16,45),uv(5),quad?xy(24,24):xy(40,24),uv(200)};
                expected.submit(reference_quad);
                if(quad){const std::uint32_t reference_tri[]={0x25808080u,xy(40,40),uv(200),xy(40,24),0x011a0000u|uv(200),xy(24,24),uv(200)};expected.submit(reference_tri);}
                check(stats.near_clipped==1 && stats.triangles==(quad?3u:2u),"Q7 fixture did not exercise original polygon clipping");
                check(actual.read_display(0,0,64,64).pixels==expected.read_display(0,0,64,64).pixels,"Body/scene/road clipped Q7 UV reference mismatch");
                PrimitiveRenderer previous;previous.upload(640,256,256,256,texture);
                auto old_packet=std::vector<std::uint32_t>(std::begin(reference_quad),std::end(reference_quad));old_packet[2]=old_packet[6]=uv(4);previous.submit(old_packet);
                if(quad){const std::uint32_t tail[]={0x25808080u,xy(40,40),uv(200),xy(40,24),0x011a0000u|uv(200),xy(24,24),uv(200)};previous.submit(tail);}
                check(actual.read_display(0,0,64,64).pixels!=previous.read_display(0,0,64,64).pixels,"Q7 reference failed to distinguish the previous byte-UV result");
            }
        }
        {
            check(model_backface_value({1,0,0},{0,1,0},{0,0,-1},{0,0,0})==-1,
                "Backface fallback must retain negative sub-unit determinant");
            check(model_backface_value({10000,0,100},{10000,100,100},{10000,0,200},{-30000,0,0})==-16,
                "Backface fallback signed-short operand wrapping");
            CarModelLod mesh;mesh.vertices={{2000,0,100,0},{2000,0,200,0},{2000,10,100,0}};
            ModelPrimitive face;face.group=0;face.vertex_count=3;face.vertices={0,1,2,0};face.words[0]=0x80000000u;face.words[3]=0x20808080;mesh.primitives={face};
            ModelView view;view.body_projection=true;view.backface_mode=ModelBackface::Body;view.focal=100;view.near_z=51;
            PrimitiveRenderer gpu;
            check(draw_model_body(gpu,mesh,view).culled==1,"Screen saturation must trigger original model backface fallback");
            view.flip_cull=true;
            check(draw_model_body(gpu,mesh,view).culled==0,"Reflected saturated model fallback sign");
            view.backface_mode=ModelBackface::World;
            for(bool mirrored:{false,true}){view.flip_cull=mirrored;
                check(draw_model_body(gpu,mesh,view).culled==1,"World fallback must not complement for a mirrored camera");}
            view.backface_mode=ModelBackface::Road;
            check(draw_model_body(gpu,mesh,view).culled==0,"Road fallback must negate for a mirrored camera");
            for(auto& vertex:mesh.vertices)vertex.z=0;view.translation[2]=100;
            check(draw_model_body(gpu,mesh,view).culled==0,"Road fallback incorrectly complements zero");
            view.backface_mode=ModelBackface::Body;
            check(draw_model_body(gpu,mesh,view).culled==1,"Body reflection must complement zero");
        }
        {
            ShowroomOptions options;options.pitch=0;
            auto xy=[](int x,int y){return std::uint32_t(std::uint16_t(x))|(std::uint32_t(std::uint16_t(y))<<16);};
            auto points=showroom_floor_points(options);
            // Original MAC translation is (0,410,6144); ring radius is 2048.
            check(points[0]==xy(160,186) && points[1]==xy(160,176) && points[17]==xy(350,186) &&
                points[33]==xy(160,205) && points[49]==xy(-30,186) && points[65]==points[1],
                "Original floor fixed-point projection/cardinal points");
            options.yaw=1024;
            check(showroom_floor_points(options)==points,"Floor camera incorrectly follows car yaw");
            options.floor_scale=2867;auto simulation=showroom_floor_points(options);
            check(simulation[1]==points[1] && simulation[2]==points[2] && simulation[17]==xy(292,186) &&
                simulation[33]==xy(160,197) && simulation[65]==xy(160,178),
                "GTMENU floor primed vertices or integer radius scaling");
        }
        {
            CarModel car;car.lods.resize(1);car.lods[0].shift=18;car.shadow.shift=16;
            car.front_radius=300;car.wheel_positions[0].y=100;
            ShowroomOptions options;options.yaw=2048;options.pitch=0;
            auto body=showroom_body_view(car,options),mirror=showroom_body_view(car,options,true),shadow=showroom_shadow_view(car,options);
            check(body.body_projection && body.near_z==286 && body.rotation==identity_rotation && body.translation==LongVector{0,-770,12288},
                "Original showroom body normalization");
            check(body.backface_mode==ModelBackface::Body && body.backface_camera_origin==ShortVector{0,770,-12288} &&
                shadow.backface_mode==ModelBackface::World && shadow.backface_camera_origin==ShortVector{0,410,-6144},
                "Original body and shadow local cameras");
            check(mirror.flip_cull && mirror.rotation==FixedMatrix{4096,0,0,0,-4096,0,0,0,4096} && mirror.translation==LongVector{0,-870,12288},
                "Showroom reflection must normalize its independent negative world height");
            check(shadow.rotation==FixedMatrix{512,0,0,0,512,0,0,0,512} && shadow.translation==LongVector{0,-410,6144},
                "Showroom shadow must use its own mesh exponent and zero ground height");
            check(body.ordering_depth_scale==0.25 && mirror.ordering_depth_scale==0.25 && shadow.ordering_depth_scale==0.5 &&
                model_ordering_depth(body.translation[2]*body.ordering_depth_scale,body)==model_ordering_depth(shadow.translation[2]*shadow.ordering_depth_scale,shadow),
                "Showroom passes do not share world ordering units");
            options.pitch=1024;
            check(showroom_body_view(car,options).translation==LongVector{0,-819,12338},"Showroom body camera-rounding order");
            check(showroom_shadow_view(car,options).translation==LongVector{0,-409,6144},"Showroom ground camera-rounding order");
        }
        {
            auto near=wheel_camera_view(identity_rotation,identity_rotation,{0,0,65536},256);
            check(near.translation==LongVector{0,0,8192} && near.rotation==FixedMatrix{512,0,0,0,512,0,0,0,512},"Original wheel normalization at 2^16 distance");
            check(near.ordering_depth_scale==1.0/32 && model_ordering_depth(8192*near.ordering_depth_scale,near)==256,"Original wheel ordering scale");
            auto close=wheel_camera_view(identity_rotation,identity_rotation,{-1,-1,8191},256);
            check(close.translation==LongVector{-1,-1,8191} && close.rotation==identity_rotation,"Original near wheel normalization");
            auto mesh=wheel_geometry(4);PrimitiveRenderer gpu;near.focal=214;
            check(draw_model_body(gpu,mesh,near).triangles>0,"Normalized wheel failed to render");
            near.translation[2]=-8192;
            auto rejected=draw_model_body(gpu,mesh,near);
            check(rejected.triangles==0 && rejected.culled==mesh.primitives.size() && rejected.near_clipped==0,"Behind-camera wheels clipped instead of rejected");
        }
        Archive arcade(read_file(std::filesystem::path(argv[1])/"ARCADE.DAT"));
        auto environment_tim=arcade.extract(0x56);
        unsigned total=0;
        for(unsigned pair=0;pair<cars.pair_count();++pair) {
            auto car=cars.load_pair(pair);auto model=car_geometry(car.model);
            check(model.primitives.size()==car.model.lods[0].primitives.size()+124,"Original wheel face count");
            const unsigned faces[]={31,23,15,11,1};
            for(unsigned lod=0;lod<car.model.lods.size();++lod) for(unsigned wheel=0;wheel<5;++wheel) {
                auto geometry=car_geometry(car.model,lod,0,120,700,wheel);
                check(geometry.vertices.size()==car.model.lods[lod].vertices.size()+faces[wheel]*16,"Wheel LOD geometry count");
            }
            PrimitiveRenderer renderer;car.texture.upload(renderer,21,384,256);
            renderer.upload_tim(environment_tim,896|(496<<16),832|(256<<16));
            const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
            ModelView view=car_showroom_view(car.model,0xe00);
            auto stats=draw_model_body(renderer,model,view);total+=stats.triangles;
            auto showroom=draw_showroom(renderer,car.model);
            check(showroom.car.primitives==model.primitives.size()+car.model.shadow.primitives.size()+stats.environment_surfaces,"Missing original shadow/environment faces");
            check(showroom.reflection.triangles>0 && showroom.floor.triangles==64,"Showroom passes missing");
            auto image=renderer.read_display(0,0,320,240);unsigned lit=0;
            for(auto pixel:image.pixels) lit+=(pixel&0xffffff)!=0;
            check(stats.primitives==model.primitives.size() && stats.triangles>0 && lit>100,"Car body did not render");
            if(pair==0) {
                auto differences=[&](const Image& other) {
                    unsigned changed=0;for(unsigned i=0;i<image.pixels.size();++i)changed+=image.pixels[i]!=other.pixels[i];
                    return changed;
                };
                ShowroomOptions no_environment;no_environment.environment=false;draw_showroom(renderer,car.model,no_environment);
                check(differences(renderer.read_display(0,0,320,240))>20,"Environment overlay has no visible effect");
                auto no_shadow=car.model;no_shadow.shadow.primitives.clear();
                draw_showroom(renderer,no_shadow);
                check(differences(renderer.read_display(0,0,320,240))>20,"Ground shadow has no visible effect");
                ShowroomOptions options;options.reflection=false;draw_showroom(renderer,car.model,options);
                check(differences(renderer.read_display(0,0,320,240))>100,"Mirror pass has no visible effect");
                options.reflection=true;options.floor=false;draw_showroom(renderer,car.model,options);
                check(differences(renderer.read_display(0,0,320,240))>100,"Floor blend has no visible effect");
                for(int yaw:{0,1024,2048,3072}) {
                    options=ShowroomOptions{};options.yaw=yaw;
                    auto turned=draw_showroom(renderer,car.model,options);
                    check(turned.car.triangles>50 && turned.reflection.triangles>50,"Showroom rotation lost geometry");
                }
            }
            if(argc>2 && pair==0) {
                Platform platform("Native car body geometry test");platform.present(image);platform.save_frame(argv[2]);
            }
        }
        CarModel wheel_fixture;wheel_fixture.front_width=wheel_fixture.rear_width=40;
        wheel_fixture.front_radius=wheel_fixture.rear_radius=100;
        wheel_fixture.wheel_positions={ModelVector{1000,0,2000,0},ModelVector{-1000,0,2000,0},ModelVector{1000,0,-2000,0},ModelVector{-1000,0,-2000,0}};
        wheel_fixture.lods.resize(1);wheel_fixture.lods[0].shift=16;
        auto wheels=car_geometry(wheel_fixture);
        // Mesh 0's first position is (4176,0,-2048) in 4.12 units.
        // Width/radius, quarter-turn and center offset place the exterior
        // at x=1000 and the spun radial edge at z=1898 in body units.
        check(wheels.vertices[0].x==1000 && wheels.vertices[0].y==0 && wheels.vertices[0].z==1898,"Wheel physical scale/placement");
        auto steered=car_geometry(wheel_fixture,0,0,300,0);
        check(steered.vertices[0].x!=wheels.vertices[0].x,"Front wheel steering ignored");
        const unsigned rear_base=31*4*2;
        check(steered.vertices[rear_base].x==wheels.vertices[rear_base].x && steered.vertices[rear_base].z==wheels.vertices[rear_base].z,"Rear wheel incorrectly steered");
        wheel_fixture.shadow.shift=15;wheel_fixture.shadow.vertices={{100,0,200,0}};
        CarModelLod shadow_target;shadow_target.shift=16;
        append_car_shadow(shadow_target,wheel_fixture);
        check(shadow_target.vertices[0].x==50 && shadow_target.vertices[0].y==-100 && shadow_target.vertices[0].z==100,"Shadow scale/ground height conversion");
        auto camera=car_showroom_view(wheel_fixture,0xe00);
        check(camera.center_x==160 && camera.center_y==148 && camera.focal==570 && camera.translation[2]>40000,"Original showroom camera configuration");
        CarModelLod fixture;fixture.vertices={{-20,-20,20,0},{20,-20,20,0},{0,20,-20,0}};
        ModelPrimitive triangle;triangle.vertex_count=3;triangle.group=0;triangle.vertices={0,1,2,0};triangle.words[3]=0x20ffffff;fixture.primitives.push_back(triangle);
        PrimitiveRenderer renderer;ModelView view;view.near_z=10;
        auto stats=draw_model_body(renderer,fixture,view);
        check(stats.near_clipped==1 && stats.triangles==2,"Near-plane crossing did not split triangle");
        view.translation[2]=-100;
        check(draw_model_body(renderer,fixture,view).triangles==0,"Behind-camera geometry rendered");
        // A screen-space square/triangle makes winding, color association and
        // depth behavior independently observable, without a car screenshot.
        fixture.vertices={{-40,-40,100,0},{40,-40,100,0},{40,40,100,0},{-40,40,100,0}};
        {
            // Highway scene object 14/model 32 straddles the camera: its back
            // face formerly covered the entire right edge of the viewport.
            CarModelLod crossing;crossing.vertices={{52,336,-64,0},{52,-124,-64,0},{52,-124,136,0},{52,336,136,0}};
            ModelPrimitive face;face.group=1;face.vertex_count=4;face.vertices={0,1,2,3};face.words[0]=0x80000000u;face.words[3]=0x28808080;
            crossing.primitives={face};ModelView crossing_view;crossing_view.focal=160;
            auto hidden=draw_model_body(renderer,crossing,crossing_view);
            check(hidden.culled==1 && hidden.triangles==0,"Near-plane back-facing quad retained");
            crossing_view.flip_cull=true;
            check(draw_model_body(renderer,crossing,crossing_view).triangles>0,"Reflected near-plane face rejected");
            crossing_view.flip_cull=false;crossing.primitives[0].words[0]=0;
            check(draw_model_body(renderer,crossing,crossing_view).triangles>0,"Two-sided near-plane face rejected");
            crossing.primitives[0].words[0]=0x80000000u;crossing.primitives[0].group=0;crossing.primitives[0].vertex_count=3;
            check(draw_model_body(renderer,crossing,crossing_view).culled==1,"Near-plane back-facing triangle retained");
            std::swap(crossing.primitives[0].vertices[0],crossing.primitives[0].vertices[2]);
            check(draw_model_body(renderer,crossing,crossing_view).triangles>0,"Near-plane front-facing triangle rejected");
        }
        view=ModelView{};view.focal=100;
        {
            // Separate blocks whose projected triangles overlap. Submit the
            // near one first; the far one must still be painted first.
            ModelDrawQueue queue;CarModelLod near_mesh;
            near_mesh.vertices={{-40,-40,100,0},{40,-40,100,0},{0,40,100,0}};
            auto red=triangle;red.words[3]=0x200000ff;near_mesh.primitives={red};
            auto far_mesh=near_mesh;far_mesh.primitives[0].words[3]=0x20ff0000;
            ModelView far_view=view;far_view.translation[2]=100;
            renderer.reset();queue.append(near_mesh,view);queue.append(far_mesh,far_view);
            // Queued packets must own their contents, not refer to source meshes.
            near_mesh.primitives.clear();far_mesh.vertices.clear();queue.draw(renderer);
            check(renderer.pixel(160,120)==31,"Separate model queues broke shared depth ordering");
            auto before=renderer.read_display(0,0,320,240);queue.draw(renderer);
            check(before.pixels==renderer.read_display(0,0,320,240).pixels,"Draw queue replayed consumed packets");
            near_mesh.primitives={red};far_mesh=near_mesh;far_mesh.primitives[0].words[3]=0x20ff0000;
            renderer.reset();queue.append(near_mesh,view);queue.append(far_mesh,view);queue.draw(renderer);
            check(renderer.pixel(160,120)==31,"Equal-depth prepend order changed across models");
            renderer.reset();auto scaled_view=view;scaled_view.vertex_scale={2,0.5,1};
            draw_model_body(renderer,near_mesh,scaled_view);auto scaled=renderer.read_display(0,0,320,240);
            auto expanded=near_mesh;for(auto& vertex:expanded.vertices){vertex.x*=2;vertex.y/=2;}
            renderer.reset();draw_model_body(renderer,expanded,view);
            check(scaled.pixels==renderer.read_display(0,0,320,240).pixels,"Native scene vertex scaling differs from expanded geometry");
        }
        for(unsigned group=0;group<8;++group) {
            renderer.reset();
            ModelPrimitive p{};p.group=group;p.vertex_count=(group&1)?4:3;p.vertices={0,1,2,3};
            p.words[3]=0x20808080;
            const unsigned extra=(group&4)?7:4;
            if(group&2) p.words[extra]=p.words[extra+1]=p.words[extra+2]=0x808080;
            if(group&4) {
                // Direct-color page at (320,256), independent of a palette.
                const std::uint16_t red=31;renderer.upload(320,256,1,1,{&red,1});
                p.words[5]=0x1000000; // texture-page bit 8: 15-bit texels
            }
            fixture.primitives={p};stats=draw_model_body(renderer,fixture,view);
            check(stats.triangles==((group&1)?2u:1u),"Primitive group triangle count");
            check(renderer.pixel(180,120)==((group&4)?31:0x4210),"Primitive group color/texture");
        }
        // Clockwise source geometry is visible; reversing it is culled only
        // when the original primitive's single-sided flag is set.
        {
            std::uint32_t mode=0xe1000200;renderer.submit({&mode,1});
            auto flat=triangle;flat.words[0]=0;flat.words[3]=0x20808080;fixture.primitives={flat};
            draw_model_body(renderer,fixture,view);check(renderer.pixel(180,120)==0x4210,"Model flat face lost its shading mode");
            fixture.primitives[0].group=2;fixture.primitives[0].words[4]=fixture.primitives[0].words[5]=0x808080;
            draw_model_body(renderer,fixture,view);check(renderer.pixel(180,120)==0x3def,"Model Gouraud face lost dithering");
            mode=0xe1000000;renderer.submit({&mode,1});
        }
        triangle.words[0]=0x80000000u;fixture.primitives={triangle};
        check(draw_model_body(renderer,fixture,view).culled==0,"Front face culled");
        std::swap(fixture.primitives[0].vertices[0],fixture.primitives[0].vertices[2]);
        check(draw_model_body(renderer,fixture,view).culled==1,"Back face retained");
        view.flip_cull=true;
        check(draw_model_body(renderer,fixture,view).culled==0,"Reflection winding not reversed");
        view.flip_cull=false;fixture.primitives[0].words[0]=0;
        check(draw_model_body(renderer,fixture,view).culled==0,"Two-sided face culled");
        renderer.reset();fixture.primitives={triangle,triangle};
        fixture.primitives[0].words[0]=fixture.primitives[1].words[0]=0;
        fixture.primitives[0].words[3]=0x200000ff;
        fixture.primitives[1].words[3]=0x2000ff00;
        draw_model_body(renderer,fixture,view);
        check(renderer.pixel(180,120)==31,"Equal-depth prepend order changed");
        fixture.primitives[0].ordering_bias=32;
        draw_model_body(renderer,fixture,view);
        check(renderer.pixel(180,120)==(31<<5),"Ordering bias did not put the red overlay behind the coplanar green face");
        {
            ModelView bucket_view=view;bucket_view.ordering_bucket_size=32;
            check(model_ordering_depth(127.9,bucket_view)==96 && model_ordering_depth(128,bucket_view)==128,"Ordering bucket boundary");
            check(model_ordering_depth(-1,bucket_view)==0 && model_ordering_depth(200000,bucket_view,3072)==4095*32+3072,"Ordering clamp/bias sequence");
            bucket_view.ordering_bias=512;
            check(model_ordering_depth(100,bucket_view,1536)==96+512+1536,"Road table base omitted");
            check(model_ordering_depth(100.5,view)==100.5,"Non-course ordering changed");
            bucket_view.ordering_bias=0;
            auto first=fixture,second=fixture;first.primitives.resize(1);second.primitives.resize(1);
            first.primitives[0].ordering_bias=second.primitives[0].ordering_bias=0;
            first.primitives[0].words[3]=0x200000ff;second.primitives[0].words[3]=0x2000ff00;
            for(auto& v:first.vertices)v.z=110;for(auto& v:second.vertices)v.z=100;
            ModelDrawQueue queue;queue.append(first,bucket_view);queue.append(second,bucket_view);queue.draw(renderer);
            check(renderer.pixel(180,120)==31,"Same-bucket prepend order lost to precise distance sorting");
            for(auto& v:first.vertices)v.z=128;
            queue.append(first,bucket_view);queue.append(second,bucket_view);queue.draw(renderer);
            check(renderer.pixel(180,120)==(31<<5),"Different buckets not sorted back to front");
        }
        CarModelLod env_fixture;
        {
            CarModelLod road;road.vertices={{0,0,100,0},{40,0,100,0},{0,20,100,0}};
            ModelPrimitive p;p.group=4;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x24808080;
            p.texture_override=true;p.texture_page=0x10b;p.texture_area_threshold=0;road.primitives={p};
            ModelView mv;mv.focal=100;mv.road_subdivision=true;
            PrimitiveRenderer gpu;std::uint16_t red=31;gpu.upload(704,0,1,1,{&red,1});
            auto split=draw_model_body(gpu,road,mv);
            check(split.triangles==4 && gpu.pixel(165,115)==red,"Road FT3 first subdivision/texture coverage");
            road.vertices[1].x=39;
            check(draw_model_body(gpu,road,mv).triangles==1,"Road FT3 subdivided below original 800 threshold");
            road.vertices[1].x=160;road.vertices[2].y=160;
            check(draw_model_body(gpu,road,mv).triangles==64,"Road FT3 adaptive 1152-area recursion");
            mv.road_subdivision=false;
            check(draw_model_body(gpu,road,mv).triangles==1,"Road subdivision affected ordinary model path");
        }
        {
            CarModelLod road;road.vertices={{0,0,100,0},{28,0,100,0},{28,28,100,0},{0,28,100,0}};
            ModelPrimitive p;p.group=5;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=0x2c808080;
            p.texture_override=true;p.texture_page=0x10b;p.texture_area_threshold=0;road.primitives={p};
            ModelView mv;mv.focal=100;mv.road_subdivision=true;
            auto render=[&](bool subdivide){PrimitiveRenderer gpu;std::uint16_t red=31;gpu.upload(704,0,1,1,{&red,1});
                mv.road_subdivision=subdivide;auto stats=draw_model_body(gpu,road,mv);return std::pair{stats,gpu.read_display(0,0,320,240)};};
            auto fast=render(true),plain=render(false);
            check(fast.first.triangles==12 && fast.second.pixels==plain.second.pixels,"Road FT4 fast six-packet path leaves gaps/overdraw");
            mv.road_clipped=true;
            auto clipped_block=render(true);
            check(clipped_block.first.triangles==8 && clipped_block.second.pixels==plain.second.pixels,"Clipped block used unclipped FT4 shortcut");
            mv.road_clipped=false;
            road.vertices[1].x=road.vertices[2].x=27;
            check(render(true).first.triangles==2,"Road FT4 split below 1568 threshold");
            for(int size:{40,80}){road.vertices[1].x=road.vertices[2].x=short(size);road.vertices[2].y=road.vertices[3].y=short(size);
                auto recursive=render(true);plain=render(false);
                check(recursive.first.triangles==(size==40?8u:32u) && recursive.second.pixels==plain.second.pixels,"Road FT4 recursion threshold or corner topology");
            }
            road.primitives[0].texture_area_threshold=-1;
            check(render(true).first.triangles==2,"Road billboard unexpectedly subdivided");
            // A solid texel cannot expose swapped UV corners or bad midpoint
            // attributes. Keep a one-to-one affine UV/screen mapping, then
            // compare both subdivision paths against unsplit rasterization.
            road.primitives[0].texture_area_threshold=0;
            std::vector<std::uint16_t> pattern(256*256);
            for(unsigned y=0;y<256;++y)for(unsigned x=0;x<256;++x)
                pattern[y*256+x]=(1+x%30)|((1+y%30)<<5)|(((x/7+y/11)%32)<<10);
            auto patterned=[&](bool subdivide){PrimitiveRenderer gpu;gpu.upload(704,0,256,256,pattern);
                mv.road_subdivision=subdivide;draw_model_body(gpu,road,mv);return gpu.read_display(0,0,320,240);};
            for(int size:{28,40,80})for(unsigned orientation=0;orientation<8;++orientation){
                road.vertices={{0,0,100,0},{short(size),0,100,0},{short(size),short(size),100,0},{0,short(size),100,0}};
                unsigned coords[4];
                for(unsigned i=0;i<4;++i){int u=(i==1 || i==2)?size:0,v=i>=2?size:0;
                    if(orientation&1)std::swap(u,v);if(orientation&2)u=size-u;if(orientation&4)v=size-v;
                    coords[i]=(128+u)|((160+v)<<8);
                }
                auto& face=road.primitives[0];face.words[4]=coords[0];face.words[5]=coords[1];face.words[6]=coords[2]|(coords[3]<<16);
                auto split=patterned(true),unsplit=patterned(false);
                check(split.pixels==unsplit.pixels,"Road FT4 subdivision altered affine patterned UVs");
                check(split.pixels[110*320+170]!=split.pixels[105*320+175],"Patterned UV fixture is uniform");
            }
        }
        // Distinct UVs, pages and CLUTs ensure selection replaces the whole
        // material, and equality uses the far triplet like original NCLIP.
        for(unsigned group=4;group<8;++group){
            CarModelLod material;material.vertices={{-10,-10,100,0},{10,-10,100,0},{10,10,100,0},{-10,10,100,0}};
            ModelPrimitive p;p.group=group;p.vertex_count=(group&1)?4:3;p.vertices={0,1,2,3};
            p.words[3]=p.words[7]=p.words[8]=p.words[9]=0x808080;
            p.texture_override=true;p.texture_page=11;p.texture_clut=0x7900;
            p.far_texture={0x79010005,0x000c0005,0x00050005};
            material.primitives={p};ModelView mv;mv.focal=100;
            auto twice_area=(group&1)?800:400;
            for(int threshold:{-1,twice_area-1,twice_area,twice_area+1}){
                PrimitiveRenderer gpu;std::uint16_t red=31,green=31<<5,near_index=0,far_index=0x0020;
                gpu.upload(0,484,1,1,{&red,1});gpu.upload(18,484,1,1,{&green,1});
                gpu.upload(704,0,1,1,{&near_index,1});gpu.upload(769,0,1,1,{&far_index,1});
                material.primitives[0].texture_area_threshold=threshold;
                draw_model_body(gpu,material,mv);
                check(gpu.pixel(165,125)==(threshold>=twice_area?green:red),"Road area material boundary/UV/page/CLUT selection");
            }
        }
        env_fixture.normals={{4096,0,0,0},{0,4096,0,0},{0,0,4096,0},{0,-4096,0,0}};
        ModelPrimitive env_quad;env_quad.group=1;env_quad.vertex_count=4;
        env_quad.words[0]=0x10000000;env_quad.words[1]=1<<19;env_quad.words[2]=2|(3<<10);
        env_fixture.primitives={env_quad};
        ModelView env_view;
        auto env=environment_geometry(env_fixture,env_view,64);
        check(env.primitives.size()==2 && env.primitives[0].words[4]==0x4080 && env.primitives[0].words[5]==0x0040 && env.primitives[0].words[6]==0x80404040,"Environment normal/quad UV packing");
        auto medal_env=environment_geometry(env_fixture,env_view,64,0x28,0x6055,192,96);
        check(medal_env.primitives[0].words[4]==0x6000 && medal_env.primitives[0].words[5]==0x20c0 && medal_env.primitives[0].words[6]==0xa0c060c0,"Medal environment origin/wrapped UV packing");
        check(medal_env.primitives[0].texture_page==0x28 && medal_env.primitives[0].texture_clut==0x6055,"Medal environment material");
        env_view.flip_cull=true;
        check(environment_geometry(env_fixture,env_view,64).primitives[0].words[5]==0x8040,"Reflected environment orientation");
        check(environment_geometry(env_fixture,env_view,0).primitives.size()==1,"Zero-intensity environment not skipped");
        env_view=ModelView{};env_view.focal=100;
        env_fixture.vertices={{-40,-40,100,0},{40,-40,100,0},{40,40,100,0}};
        env_fixture.normals={{0,0,4096,0}};
        triangle.words[0]=0x10000000;triangle.words[1]=triangle.words[2]=0;triangle.words[3]=0x20404040;
        env_fixture.primitives={triangle};renderer.reset();
        const std::uint16_t white=0xffff;renderer.upload(896,320,1,1,{&white,1});
        auto layered=environment_geometry(env_fixture,env_view,64,0x13d,0);
        draw_model_body(renderer,layered,env_view);
        check((renderer.pixel(180,120)&0x7fff)==0x5ef7,"Environment blend/material/ordering");
        bool invalid_normal=false;env_fixture.primitives[0].words[1]=1023<<9;
        try{environment_geometry(env_fixture,env_view,64);}catch(const std::runtime_error&){invalid_normal=true;}
        check(invalid_normal,"Invalid environment normal accepted");
        std::cout<<"PASS: native textured/Gouraud body geometry for 40 cars, "<<total<<" triangles; near-plane clipping. Original wheels, shadow meshes, floor and reflection included; environment overlays included.\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
