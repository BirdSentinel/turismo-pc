#include "sky.hpp"
#include "sky_projection.hpp"
#include "course_renderer.hpp"
#include "platform.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");SystemData system(argv[1]);
    std::set<unsigned> ids(system.course_skies.begin(),system.course_skies.end());unsigned images=0,triangles=0,changed=0;
    Platform platform;std::filesystem::create_directories(argv[2]);
    {
        // Original sky OT has two fixed layers, each prepended in file order.
        // Project coincident triangles at different depths to distinguish this
        // from the car renderer's min-Z sorting, in both layer assignments.
        SkyAssets fixture(argv[1],*ids.begin());auto& mesh=fixture.models[0];
        mesh.vertices={{-32,-32,200,0},{32,-32,200,0},{0,32,200,0},
                       {-16,-16,100,0},{16,-16,100,0},{0,16,100,0}};
        ModelPrimitive far,near;far.vertex_count=near.vertex_count=3;
        far.vertices={0,1,2,0};near.vertices={3,4,5,0};
        far.words[3]=0x200000ffu;near.words[3]=0x2000ff00u;
        ModelView view;view.focal=100;view.center_x=view.center_y=32;
        for(unsigned layers=0;layers<3;++layers){
            far.ordering_bias=layers==1?1:0;near.ordering_bias=layers==2?1:0;
            mesh.primitives={far,near};PrimitiveRenderer gpu;
            draw_sky(gpu,fixture,view,64,64);
            check(gpu.pixel(32,32)==(layers==1?0x3e0:31),"Sky lost fixed two-layer/prepend ordering");
        }
    }
    {
        SkyAssets fixture(argv[1],*ids.begin());fixture.fill_colors={0x200000ffu,0x2000ff00u};
        // Horizontal horizons exercise the original two Q12 corner products
        // and integer edge intersection, which differ from per-pixel signs.
        unsigned corrected_pixels=0;
        for(int focal:{55,214})for(int h:{32,120,240})for(int tilt:{-2048,-128,0,128,2048}){
            ModelView v;v.focal=focal;v.center_x=55;v.center_y=h/2;v.rotation={4096,0,0,0,4096,0,0,static_cast<short>(tilt),4096};
            PrimitiveRenderer gpu;draw_sky_backdrop(gpu,fixture,v,110,h);
            int top=v.center_y*4096/focal+tilt,bottom=(v.center_y-h)*4096/focal+tilt;
            int cut=top>=0 && bottom<0?-(h*top)/(bottom-top):top<0?0:h;
            for(int y=0;y<h;++y)for(int x=0;x<110;++x){
                check(gpu.pixel(x,y)==(y<cut?31:0x3e0),"Original fixed-point sky horizon raster mismatch");
                corrected_pixels+=gpu.pixel(x,y)!=((4096*(v.center_y-y)+tilt*focal)>=0?31:0x3e0);
            }
        }
        check(corrected_pixels>0,"Horizon fixtures did not distinguish previous per-pixel sign fill");
        std::cout<<"Original integer horizon corrects "<<corrected_pixels<<" fixture pixels\n";
    }
    {
        SkyAssets fixture(argv[1],*ids.begin());auto& mesh=fixture.models[0];
        fixture.fill_colors={0x20000000u,0x20000000u};
        for(unsigned group=0;group<8;++group)for(int z:{-1,0,49,50,51,100}){
            mesh.vertices={{-8,-8,100,0},{8,-8,100,0},{-8,8,static_cast<short>(z),0},{8,8,100,0}};
            ModelPrimitive p;p.group=group;p.vertex_count=(group&1)?4:3;p.vertices={0,1,2,3};
            p.words[3]=(0x20u+group*4u)<<24|0x808080u;mesh.primitives={p};
            ModelView v;v.focal=100;v.center_x=v.center_y=32;
            PrimitiveRenderer gpu;auto stats=draw_sky(gpu,fixture,v,64,64);
            check(stats.culled==(z<=50?1u:0u),"Sky divide overflow boundary rejection differs from original");
            if(z<=50)check(stats.triangles==0 && stats.near_clipped==0,"Invalid sky polygon was clipped instead of rejected");
        }
        // H>=1024 retains original SZ rejection and the H/2+1 near plane.
        ModelView large;large.focal=1024;large.center_x=large.center_y=32;
        mesh.vertices={{-8,-8,500,0},{8,-8,500,0},{0,8,500,0}};
        ModelPrimitive p;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x20808080u;mesh.primitives={p};
        PrimitiveRenderer gpu;check(draw_sky(gpu,fixture,large,64,64).triangles==0,"Large-H sky ignored original SZ OR rejection");
        for(unsigned group=0;group<8;++group)for(int z:{500,511,512,513,1024}){
            mesh.vertices={{-8,-8,short(z),0},{8,-8,short(z),0},{-8,8,short(z),0},{8,8,short(z),0}};
            ModelPrimitive boundary;boundary.group=group;boundary.vertex_count=(group&1)?4:3;
            boundary.vertices={0,1,2,3};boundary.words[3]=(0x20u+group*4u)<<24|0x808080u;mesh.primitives={boundary};
            PrimitiveRenderer target;auto stats=draw_sky(target,fixture,large,64,64);
            check((stats.triangles!=0)==(z>=513),"Large-H sky near-depth boundary");
            if(z==500)check(stats.culled==((group&1)?0u:1u),"Large-H triangle/quad early guards were conflated");
        }
        // Direct large-H packets must retain GTE floor rounding, rather than
        // the generic floating projection's truncation towards zero.
        mesh.vertices={{-8,-1,3000,0},{8,-1,3000,0},{0,8,3000,0}};
        p.words[3]=0x200000ffu;mesh.primitives={p};
        PrimitiveRenderer actual,expected;draw_sky(actual,fixture,large,64,64);draw_sky_backdrop(expected,fixture,large,64,64);
        const std::uint32_t packet[]={0x200000ffu,29u|(32u<<16),34u|(32u<<16),32u|(29u<<16)};expected.submit(packet);
        check(actual.read_display(0,0,64,64).pixels==expected.read_display(0,0,64,64).pixels,"Large-H direct sky projection lost integer rounding");
        // An errored vertex is clipped when another depth makes the original
        // SZ-OR guard pass. The small-H branch would reject the whole polygon.
        mesh.vertices={{-8,-8,500,0},{8,-8,1024,0},{0,8,1024,0}};
        PrimitiveRenderer crossing;auto clipped=draw_sky(crossing,fixture,large,64,64);
        check(clipped.triangles>0 && clipped.near_clipped==1,"Large-H sky crossing was not clipped");
        // All projections are valid, but the original triangle's horizontal
        // span exceeds 1023. Clip before sending packets to the rasterizer,
        // whose size guard would otherwise discard the entire visible sky.
        mesh.vertices={{-500,-50,1024,0},{600,-50,1024,0},{0,100,1024,0}};
        PrimitiveRenderer wide;auto subdivided=draw_sky(wide,fixture,large,64,64);
        check(subdivided.triangles>1 && wide.pixel(32,32)==31,"Large-H sky span overflow was not clipped before raster rejection");
        // Original COPY_UV3 uses Q7 texel centres. At this edge the clipped
        // coordinate is 5, while prematurely interpolating integer UVs gives
        // 4. Compare with an explicit original-style output packet.
        mesh.vertices={{-8,-8,500,0},{8,-8,1024,0},{0,8,1024,0}};
        p.group=4;p.words[3]=0x25808080u;p.words[4]=0;p.words[5]=200;p.words[6]=200;
        p.texture_override=true;p.texture_page=0x11a;mesh.primitives={p};
        std::array<std::uint16_t,256> strip{};for(unsigned i=0;i<strip.size();++i)strip[i]=std::uint16_t(0x8000|(i%31+1)|(((i*7)%32)<<5));
        PrimitiveRenderer tex_actual,tex_expected;tex_actual.upload(640,256,256,1,strip);tex_expected.upload(640,256,256,1,strip);
        draw_sky(tex_actual,fixture,large,64,64);draw_sky_backdrop(tex_expected,fixture,large,64,64);
        // The negated Y matrix rounds the two edge intersections differently:
        // (-8,-8,513) and (-8,-7,513) in upward-positive native coordinates.
        const std::uint32_t clipped_texture[]={0x2d808080u,16u|(47u<<16),5,40u|(40u<<16),0x011a00c8u,16u|(45u<<16),5,32u|(24u<<16),200};tex_expected.submit(clipped_texture);
        check(tex_actual.read_display(0,0,64,64).pixels==tex_expected.read_display(0,0,64,64).pixels,"Large-H sky clipped Q7 UV/reference packet mismatch");
    }
    {
        // Published UNR edge cases include saturation WITHOUT divide overflow.
        check(sky_projection_ratio(1,1)==65536 && sky_projection_ratio(1,3)==21845 &&
              sky_projection_ratio(2,3)==43691 && sky_projection_ratio(0xfe3f,0x7f20)==0x1ffff,
              "Sky UNR reciprocal reference values");
        auto negative=project_sky_vertex(-1,-1,3,1,0,0);
        check(negative.xy==0xffffffffu && !negative.error,"Sky negative screen rounding");
        check(!project_sky_vertex(0,0,0x7f20,0xfe3f,0,0).error,"UNR saturation incorrectly raises divide overflow");
        check(!project_sky_vertex(0,0,40000,214,32,32).error,"IR3-only saturation incorrectly rejects sky");
        check(project_sky_vertex(0,0,65536,214,32,32).error,"Sky depth saturation ignored");
        check(project_sky_vertex(32768,0,65535,1,0,0).error && project_sky_vertex(0,-32769,65535,1,0,0).error,"Sky IR1/IR2 saturation ignored");
        for(int coord:{-1025,-1024,1023,1024}){
            auto projected=project_sky_vertex(coord,coord,100,100,0,0);
            check(projected.error==(coord< -1024 || coord>1023),"Sky screen saturation boundary");
        }
        SkyAssets fixture(argv[1],*ids.begin());fixture.fill_colors={0x20000000u,0x20000000u};
        auto& mesh=fixture.models[0];mesh.vertices={{-8,-1,100,0},{8,-1,100,0},{0,3,100,0}};
        ModelPrimitive p;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x200000ffu;mesh.primitives={p};
        ModelView view;view.focal=100;view.center_x=view.center_y=32;view.rotation={4096,0,0,0,2048,0,0,0,4096};
        PrimitiveRenderer actual,expected;draw_sky(actual,fixture,view,64,64);draw_sky_backdrop(expected,fixture,view,64,64);
        const std::uint32_t packet[]={0x200000ffu,24u|(32u<<16),40u|(32u<<16),32u|(30u<<16)};
        expected.submit(packet);
        check(actual.read_display(0,0,64,64).pixels==expected.read_display(0,0,64,64).pixels,"Sky negated matrix-row rounding/packet mismatch");
    }
    Archive backgrounds(read_file(std::filesystem::path(argv[1])/"BG.DAT"));
    unsigned color_packets=0;
    for(auto id:ids){SkyAssets sky(argv[1],id);
        const auto raw=backgrounds.extract(id*2+1);
        auto half=[&](unsigned p){return unsigned(raw.at(p))|(unsigned(raw.at(p+1))<<8);};
        auto word=[&](unsigned p){return half(p)|(half(p+2)<<16);};
        unsigned offset=56+word(36)*8;
        constexpr unsigned strides[]={28,32,36,44,40,48,48,60};
        for(unsigned list=0;list<2;++list){unsigned index=0;
            for(unsigned group=0;group<8;++group)for(unsigned i=0;i<half(40+group*2);++i,offset+=strides[group]){
                const auto& primitive=sky.models[list].primitives.at(index++);
                check(primitive.ordering_bias==((raw.at(offset+3)&1)?0:1),"Sky archive layer flag lost during decoding");
                const unsigned source_indices[]={word(offset)&4095,(word(offset)>>12)&4095,
                    word(offset+4)&4095,(word(offset+4)>>12)&4095};
                const unsigned order[]={0,1,(group&1)?3u:2u,2};
                for(unsigned k=0;k<primitive.vertex_count;++k)
                    check(primitive.vertices[order[k]]==source_indices[k],"Sky packet vertex association changed");
                if(group<4){
                    // Copy original packet colors directly, bypassing sky and
                    // generic model color decoding. Use known projected XY to
                    // isolate color association from GTE/clipping rounding.
                    CarModelLod fixture;fixture.vertices={{-16,16,100,0},{16,16,100,0},{-16,-16,100,0},{16,-16,100,0}};
                    auto p=primitive;p.vertices={0,1,(group&1)?3u:2u,2};fixture.primitives={p};
                    ModelView v;v.focal=100;v.center_x=v.center_y=32;
                    PrimitiveRenderer actual,expected;draw_model_body(actual,fixture,v);
                    constexpr unsigned xy[]={16|(16<<16),48|(16<<16),16|(48<<16),48|(48<<16)};
                    std::vector<std::uint32_t> packet;
                    for(unsigned k=0;k<primitive.vertex_count;++k){
                        if(!k || (group&2))packet.push_back(word(offset+12+((group&2)?k*8:0)));
                        packet.push_back(xy[k]);
                    }
                    expected.submit(packet);
                    check(actual.read_display(0,0,64,64).pixels==expected.read_display(0,0,64,64).pixels,"Original sky packet colors differ from native model shading");
                    ++color_packets;
                }
            }
            check(index==sky.models[list].primitives.size(),"Sky layer audit omitted primitives");
        }
        for(unsigned mode=0;mode<3;++mode)for(int yaw:{0,1024,2048,3072})for(int pitch:{-128,128})for(unsigned list=0;list<2;++list){
            CourseView camera;camera.focal=214;camera.center_y=104;
            if(mode==1){camera.viewport_height=120;camera.center_y=52;}
            if(mode==2){camera.viewport_width=110;camera.viewport_height=32;camera.center_x=55;camera.center_y=16;camera.focal=55;camera.margin_x=camera.margin_y=8;camera.mirrored=true;}
            camera.rotation=matrix_transpose(rotation_yxz(yaw,pitch,0));
            ModelView view;view.rotation=camera.rotation;view.focal=camera.focal;view.center_x=camera.center_x;view.center_y=camera.center_y;view.flip_cull=camera.mirrored;view.clip_planes=course_clip_planes(camera);
            PrimitiveRenderer gpu;sky.upload(gpu);const std::uint32_t area=0xe4000000u|(camera.viewport_width-1)|((camera.viewport_height-1)<<10);gpu.submit({&area,1});
            auto stats=draw_sky(gpu,sky,view,camera.viewport_width,camera.viewport_height,list);triangles+=stats.triangles;
            auto original=gpu.read_display(0,0,camera.viewport_width,camera.viewport_height);
            // Prior HUD/material state must not change the next sky or scene.
            const std::uint32_t dirty[]={0xe1000040u,0xe20fffffu};gpu.submit(dirty);
            draw_sky(gpu,sky,view,camera.viewport_width,camera.viewport_height,list);
            check(original.pixels==gpu.read_display(0,0,camera.viewport_width,camera.viewport_height).pixels,"Sky inherited previous view's material state");
            const std::uint32_t probe[]={0x38808080u,0,0x808080u,4,0x808080u,4u<<16,0x808080u,4u|(4u<<16)};
            gpu.submit(probe);
            constexpr int levels[]={15,16,15,16,16,15,16,15,15,16,15,16,16,15,16,15};
            for(unsigned y=0;y<4;++y)for(unsigned x=0;x<4;++x){unsigned n=levels[y*4+x];
                check(gpu.pixel(x,y)==(n|(n<<5)|(n<<10)),"Scene did not retain original draw-environment dithering");}
            view.translation={0x100000,-0x80000,0x400000};draw_sky(gpu,sky,view,camera.viewport_width,camera.viewport_height,list);
            check(original.pixels==gpu.read_display(0,0,camera.viewport_width,camera.viewport_height).pixels,"Clipped sky acquired camera translation/parallax");
            view.clip_planes={};draw_sky(gpu,sky,view,camera.viewport_width,camera.viewport_height,list);
            changed+=original.pixels!=gpu.read_display(0,0,camera.viewport_width,camera.viewport_height).pixels;
            if(id==*ids.begin() && yaw==0 && pitch==128 && list==0){
                platform.present(gpu.read_display(0,0,camera.viewport_width,camera.viewport_height));platform.save_frame(std::filesystem::path(argv[2])/("sky-unclipped-"+std::to_string(mode)+".bmp"));
                platform.present(original);platform.save_frame(std::filesystem::path(argv[2])/("sky-frustum-"+std::to_string(mode)+".bmp"));}
            ++images;
        }
    }
    unsigned zoom_images=0,zoom_triangles=0;
    for(auto id:ids){SkyAssets sky(argv[1],id);
        for(int focal:{1024,2048,4096})for(int yaw:{0,1024,2048,3072})for(int pitch:{0,128})for(unsigned list=0;list<2;++list){
            CourseView camera;camera.focal=focal;camera.rotation=matrix_transpose(rotation_yxz(yaw,pitch,0));
            ModelView view;view.focal=focal;view.rotation=camera.rotation;view.clip_planes=course_clip_planes(camera);
            PrimitiveRenderer gpu;sky.upload(gpu);const std::uint32_t bounds=0xe4000000u|319|(239<<10);gpu.submit({&bounds,1});
            auto stats=draw_sky(gpu,sky,view);zoom_triangles+=stats.triangles;
            auto first=gpu.read_display(0,0,320,240);
            view.translation={0x100000,-0x80000,0x400000};draw_sky(gpu,sky,view);
            check(first.pixels==gpu.read_display(0,0,320,240).pixels,"Large-H sky acquired camera parallax");
            if(id==*ids.begin() && yaw==0 && pitch==128 && list==0){platform.present(first);platform.save_frame(std::filesystem::path(argv[2])/("sky-zoom-"+std::to_string(focal)+".bmp"));}
            ++zoom_images;
        }
    }
    check(zoom_triangles>0,"Large-H sky catalog produced no geometry");
    std::cout<<"PASS: "<<zoom_images<<" original large-H sky images, "<<zoom_triangles<<" triangles; projection, near-plane and translation checks\n";
    check(images>0 && triangles>0 && changed==0 && color_packets>0,"Direct sky path changed under software frustum clipping or lacked colors");
    std::cout<<"PASS: "<<color_packets<<" original untextured sky packets match native shading pixel-for-pixel; all vertex associations match\n";
    std::cout<<"PASS: "<<ids.size()<<" original skies, "<<images<<" full/split/mirror images across yaw/pitch and both lists; "<<triangles<<" triangles; "<<changed<<" images differ under frustum clipping (expected zero for direct sky); sky translation invariant\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
