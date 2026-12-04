#include "race_car_pose.hpp"
#include "race_car_assets.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    {
        RaceCarPose pose;CourseView camera;camera.focal=214;
        pose.ground_position={-1,-1,65536};auto view=race_shadow_model_view(pose,camera,16);
        check(view.rotation==identity_rotation && view.translation==LongVector{-1,-1,4096},"Shadow minimum exponent / negative coordinate rounding");
        check(view.near_z==108 && view.ordering_depth_scale==0.0625,"Shadow normalized near/depth units");
        check(view.backface_mode==ModelBackface::World && view.backface_camera_origin==ShortVector{1,1,-4096},"Original shadow local camera");
        pose.ground_position={0,0,1<<20};view=race_shadow_model_view(pose,camera,16);
        check(view.rotation==FixedMatrix{256,0,0,0,256,0,0,0,256} && view.translation[2]==4096 && view.ordering_depth_scale==1,"Shadow 12-bit position budget");
        pose.ground_position[2]-=1;view=race_shadow_model_view(pose,camera,16);
        check(view.rotation[0]==512 && view.translation[2]==8191 && view.ordering_depth_scale==0.5,"Shadow distance exponent boundary");
        camera.rotation[4]=4095;pose.ground_position={0,16,65536};view=race_shadow_model_view(pose,camera,16);
        check(view.translation[1]==1,"Shadow Y negation before Q12 rounding");
    }
    check(argc==3,"Need data and output");SystemData system(argv[1]);RaceCars cars(argv[1],system);unsigned meshes=0,primitives=0;
    {
        RaceCarPose pose;CourseView camera;auto view=race_body_model_view(pose,camera,20);
        check(classify_model_bounds({-10,-10,100},{10,10,120},view,camera)==CourseBlockVisibility::Inside,"Body bounds inside frustum");
        check(classify_model_bounds({-10,-10,70},{10,10,100},view,camera)==CourseBlockVisibility::Clipped,"Body bounds crossing near plane");
        check(classify_model_bounds({500,-10,100},{600,10,120},view,camera)==CourseBlockVisibility::Outside,"Body bounds outside side plane");
        check(classify_model_bounds({-10,-10,-120},{10,10,-100},view,camera)==CourseBlockVisibility::Outside,"Body bounds behind camera");
        CarModel model;model.lods.resize(1);auto& mesh=model.lods[0];mesh.shift=20;mesh.squared_switch_distance=0x7fffffff;
        mesh.bbox_min={500,-10,100,0};mesh.bbox_max={600,10,120,0};
        mesh.vertices={{500,-10,100,0},{600,-10,100,0},{550,10,120,0}};
        ModelPrimitive p;p.group=0;p.vertex_count=3;p.vertices={0,1,2,0};mesh.primitives={p};model.shadow=mesh;
        ModelDrawQueue queue;
        check(append_race_car_body(queue,model,pose,camera).primitives==0,"Rejected body reached primitive renderer");
        check(append_race_car_shadow(queue,model,pose,camera).primitives==0,"Rejected shadow reached primitive renderer");
        // A body rejected by car_body_render also suppresses its wheels.
        // Invalid wheel dimensions would throw if that path were entered.
        CarPhys car{};check(append_race_car(queue,model,car,pose,camera,false).primitives==0,"Rejected body retained its other passes");
    }
    // Both car-body and shadow callers must pass the camera's padded frustum,
    // including the smaller mirror viewport, to the common polygon renderer.
    for(bool shadow:{false,true})for(bool mirror:{false,true})for(int margin:{0,8}){
        CarModel synthetic;synthetic.lods.resize(1);auto& mesh=synthetic.lods[0];mesh.shift=20;
        mesh.vertices={{-200,-200,100,0},{200,-200,100,0},{200,200,100,0},{-200,200,100,0}};
        mesh.bbox_min={-200,-200,100,0};mesh.bbox_max={200,200,100,0};
        ModelPrimitive p;p.group=1;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=shadow?0:0xff;mesh.primitives={p};synthetic.shadow=mesh;
        CourseView camera;camera.focal=100;camera.viewport_width=mirror?110:200;camera.viewport_height=mirror?32:200;
        camera.center_x=camera.viewport_width/2;camera.center_y=camera.viewport_height/2;camera.margin_x=camera.margin_y=margin;camera.mirrored=mirror;
        RaceCarPose pose;pose.environment_fade=4096;
        PrimitiveRenderer actual,expected;const std::uint32_t background[]={0x60808080u,0,320u|(240u<<16)};actual.submit(background);expected.submit(background);
        ModelDrawQueue queue;auto stats=shadow?append_race_car_shadow(queue,synthetic,pose,camera):append_race_car_body(queue,synthetic,pose,camera);queue.draw(actual);
        check(stats.triangles==2,"Body/shadow side-clipping topology");
        // Q12 normalization may move a screen boundary by <1 pixel. The
        // interior and well-outside regions must still be exact and isolated.
        unsigned changed=0;
        auto image=actual.read_display(0,0,320,240),base=expected.read_display(0,0,320,240);
        for(int y=0;y<240;++y)for(int x=0;x<320;++x){auto at=y*320+x;
            if(x<camera.viewport_width-1 && y<camera.viewport_height-1){check((image.pixels[at]&0xffffff)==(shadow?0u:0xff0000u),"Body/shadow frustum lost interior");++changed;}
            if(x>camera.viewport_width+margin+1 || y>camera.viewport_height+margin+1)check(image.pixels[at]==base.pixels[at],"Body/shadow emitted beyond padded camera sides");
        }
        check(changed>0,"Empty body/shadow frustum fixture");
    }
    for(unsigned bank=0;bank<2;++bank)for(unsigned id=0;id<cars.car_count();++id){auto asset=cars.load(id,bank);auto& shadow=asset.model.shadow;
        check(shadow.vertices.size()==asset.model.compact_shadow_records.size()/8+asset.model.wide_shadow_records.size()/8,"Original shadow vertex count");
        check(shadow.primitives.size()==asset.model.compact_shadow_records.size()/24+asset.model.wide_shadow_records.size()/32,"Original shadow primitive count");
        for(const auto& p:shadow.primitives){check((p.words[3]&0x00ffffff)==0 && !(p.words[3]&0x02000000),"Shadow must be opaque black");
            check(p.words[1]&0x80000000u,"Shadow maximum-depth selection");}
        ++meshes;primitives+=unsigned(shadow.primitives.size());
    }
    auto car=cars.load(system.car_index("tspnn"),0);RaceCarPose pose;CourseView camera;
    camera.position={0,0x60000,-0x120000};camera.rotation=matrix_transpose(rotation_yxz(0,-256,0));camera.focal=214;
    auto render=[&](const RaceCarPose& p,const CourseView& c,unsigned lod,int layer){
        PrimitiveRenderer gpu;const std::uint32_t background[]={0x60808080,0,320u|(240u<<16)};gpu.submit(background);
        ModelDrawQueue queue;auto stats=append_race_car_shadow(queue,car.model,p,c,lod);
        if(layer){auto surface=car.model.shadow;for(auto& prim:surface.primitives)prim.words[3]=(prim.words[3]&0xff000000)|0x0000ff;
            // Same footprint, deliberately different OT bias: this checks
            // occlusion independently of the scalar matrix fixtures above.
            auto v=race_shadow_model_view(p,c,car.model.shadow.shift);v.ordering_bias=layer*512;
            queue.append(surface,v);
        }
        queue.draw(gpu);return std::pair{gpu.read_display(0,0,320,240),stats};
    };
    auto [base,stats]=render(pose,camera,0,0);unsigned black=0;
    for(auto pixel:base.pixels)black+=(pixel&0xffffff)==0;
    check(black>100 && stats.triangles>0,"Original Supra shadow invisible");
    check(render(pose,camera,1,0).first.pixels==base.pixels,"Shadow differs at supported LOD 1");
    auto [far,far_stats]=render(pose,camera,2,0);check(far_stats.triangles==0,"Unsupported far LOD shadow");
    for(auto pixel:far.pixels)check((pixel&0xffffff)!=0,"Far LOD emitted a shadow");
    pose.position={0x100000,0x200000,0x300000};pose.rotation=rotation_yxz(500,400,-200);
    check(render(pose,camera,0,0).first.pixels==base.pixels,"Shadow incorrectly follows body bounce/roll");
    pose.ground_rotation=rotation_yxz(0,150,300);check(render(pose,camera,0,0).first.pixels!=base.pixels,"Shadow ignores ground tilt");pose.ground_rotation=identity_rotation;
    for(unsigned j=0;j<3;++j){pose.ground_position[j]+=0x400000;camera.position[j]+=0x400000;}
    check(render(pose,camera,0,0).first.pixels==base.pixels,"Shadow world/camera translation mismatch");
    check(render(pose,camera,0,1).first.pixels==base.pixels,"Road ordering bias hides the shadow");
    auto foreground=render(pose,camera,0,-1).first;unsigned red=0;
    for(auto pixel:foreground.pixels){check((pixel&0xffffff)!=0,"Shadow covers nearer geometry");red+=(pixel&0xffffff)==0xff0000;}
    check(red==black,"Foreground does not cover the same shadow footprint");
    std::filesystem::path out(argv[2]);std::filesystem::create_directories(out);
    auto* surface=SDL_CreateSurfaceFrom(320,240,SDL_PIXELFORMAT_ARGB8888,base.pixels.data(),320*4);
    check(surface && SDL_SaveBMP(surface,(out/"supra-ground-shadow.bmp").string().c_str()),"Save shadow capture");SDL_DestroySurface(surface);
    std::cout<<meshes<<" original shadow meshes, "<<primitives<<" primitives; "<<black<<" Supra shadow pixels; ground placement, LOD and depth occlusion passed\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
