#include "course_renderer.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool v,const char* why){if(!v)throw std::runtime_error(why);}
void capture(PrimitiveRenderer& gpu,const std::filesystem::path& path){auto image=gpu.read_display(0,0,320,240);
    auto* surface=SDL_CreateSurfaceFrom(320,240,SDL_PIXELFORMAT_ARGB8888,image.pixels.data(),320*4);
    check(surface && SDL_SaveBMP(surface,path.string().c_str()),"Save flare image");SDL_DestroySurface(surface);
}
void clip(PrimitiveRenderer& gpu){const std::uint32_t p=0xe4000000u|319|(239<<10);gpu.submit({&p,1});}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output");std::filesystem::path out(argv[2]);std::filesystem::create_directories(out);
    PrimitiveRenderer gpu;clip(gpu);ModelDrawQueue queue;
    queue.append_light_flare(160,120,100,4096,0x80c0ff,1000);queue.draw(gpu);
    check(gpu.pixel(160,120)!=0,"Flare core missing");check(gpu.pixel(5,5)==0,"Flare spills across screen");capture(gpu,out/"flare-front.bmp");
    gpu=PrimitiveRenderer{};clip(gpu);queue.append_light_flare(160,120,100,2048,0x80c0ff,1000);queue.draw(gpu);capture(gpu,out/"flare-oblique.bmp");
    // Independent front-facing radius-100 packet coordinates after the
    // original RTPT with H=TRZ. H=116 gives UNR=65535; H=267 gives 65537.
    for(int focal:{116,267}){
        const std::array<std::array<int,2>,6> outer=focal==116?
            std::array<std::array<int,2>,6>{{{0,99},{85,49},{85,-50},{0,-100},{-86,-50},{-86,49}}}:
            std::array<std::array<int,2>,6>{{{0,100},{86,50},{86,-51},{0,-101},{-87,-51},{-87,50}}};
        const std::array<std::array<int,2>,6> core=focal==116?
            std::array<std::array<int,2>,6>{{{0,0},{0,0},{0,0},{0,-1},{0,-1},{-1,0}}}:
            std::array<std::array<int,2>,6>{{{0,1},{0,1},{1,0},{0,-2},{0,-2},{-2,0}}};
        auto xy=[](std::array<int,2> p){return unsigned(160+p[0])|(unsigned(120+p[1])<<16);};
        PrimitiveRenderer actual,expected,old;clip(actual);clip(expected);clip(old);
        ModelDrawQueue q;q.append_light_flare(160,120,100,4096,0xffffff,1000,focal);q.draw(actual);
        q.append_light_flare(160,120,100,4096,0xffffff,1000,160);q.draw(old);
        const std::uint32_t state=0xe1000220u;expected.submit({&state,1});
        for(unsigned i=0;i<6;++i){const auto j=(i+1)%6;
            const std::uint32_t packet[]={0x3bffffffu,xy({0,0}),0x999999u,xy(core[j]),0x999999u,xy(core[i]),0,xy(outer[i])};expected.submit(packet);}
        for(unsigned i=0;i<6;++i){const auto j=(i+1)%6;
            const std::uint32_t packet[]={0x337f7f7fu,xy(core[j]),0,xy(outer[i]),0,xy(outer[j])};expected.submit(packet);}
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Flare secondary projection differs from original RTPT packets");
        check(actual.read_display(0,0,320,240).pixels!=old.read_display(0,0,320,240).pixels,"Flare focal fixture failed to detect omitted UNR projection");
    }
    // Opaque foreground geometry must hide an older light regardless of append order.
    CarModelLod cover;cover.vertices={{-1000,-1000,0,0},{1000,-1000,0,0},{1000,1000,0,0},{-1000,1000,0,0}};
    ModelPrimitive p;p.group=1;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=0x280000ff;cover.primitives.push_back(p);
    ModelView view;view.focal=160;view.translation={0,0,500};
    // At this projection the original fixture spans 640 pixels vertically,
    // so hardware rejects it before viewport clipping. Keep that negative
    // case, then use a valid 320x320 foreground for the occlusion checks.
    gpu=PrimitiveRenderer{};clip(gpu);queue.append(cover,view);queue.draw(gpu);
    check(gpu.pixel(160,120)==0,"Oversized flare occluder escaped the hardware size guard");
    for(auto& vertex:cover.vertices){vertex.x/=2;vertex.y/=2;}
    gpu=PrimitiveRenderer{};clip(gpu);queue.append_light_flare(160,120,100,4096,0xffffff,1000);queue.append(cover,view);queue.draw(gpu);
    check((gpu.pixel(160,120)&0x7fff)==31,"Foreground did not occlude light");
    gpu=PrimitiveRenderer{};clip(gpu);queue.append(cover,view);queue.append_light_flare(160,120,100,4096,0xffffff,250);queue.draw(gpu);
    check((gpu.pixel(160,120)&0x7fe0)!=0,"Near light failed additive blending");
    RaceCourseAssets fixture(argv[1],0);fixture.geometry.assign(20,0);RaceCourseAssets::Mesh mesh;mesh.flare_count=1;
    auto put=[&](unsigned at,unsigned n){fixture.geometry[at]=n&255;fixture.geometry[at+1]=(n>>8)&255;};
    put(2,1000);put(6,100);put(10,0xf000);put(16,0xffff);put(18,255);
    view.translation={0,0,0};
    check(append_course_flares(queue,fixture,mesh,view,true)==1,"Front light rejected");
    put(10,4096);check(append_course_flares(queue,fixture,mesh,view,true)==0,"Back-facing light visible");
    put(10,0);check(append_course_flares(queue,fixture,mesh,view,true)==0,"Zero-direction light visible");
    put(10,0xf000);put(2,0xffff);check(append_course_flares(queue,fixture,mesh,view,true)==0,"Light behind camera visible");
    // Both asset callers must forward the active focal length to the second
    // projection, not silently use the isolated shape helper's default.
    for(bool road:{false,true})for(int focal:{116,267}){
        put(2,road?500:0);put(4,road?0:500);put(10,road?0xf000:0);put(12,road?0:0xf000);
        ModelView normalized;normalized.road_projection=road;normalized.scene_projection=!road;
        normalized.focal=focal;normalized.near_z=(focal>>1)+1;
        PrimitiveRenderer actual,expected;clip(actual);clip(expected);ModelDrawQueue q,reference;
        check(append_course_flares(q,fixture,mesh,normalized,road)==1,"Focal-length flare fixture rejected");q.draw(actual);
        reference.append_light_flare(160,120,100,4096,0xffffff,500,focal);reference.draw(expected);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Road/scene flare lost active focal length");
    }
    put(4,0);put(10,0xf000);put(12,0);
    // Original block normalization shifts both radius and IR0 before GPF.
    // Use a directly facing light to isolate radius/projection from the
    // separately tested integer off-axis facing calculation.
    put(2,1000);queue=ModelDrawQueue{};
    for(unsigned shift=0;shift<3;++shift){
        ModelView normalized;normalized.road_projection=true;normalized.focal=160;
        normalized.near_z=81;normalized.ordering_depth_scale=1u<<shift;
        normalized.ordering_bucket_size=32;
        auto diagonal=static_cast<short>(4096>>shift);
        normalized.rotation={diagonal,0,0,0,diagonal,0,0,0,diagonal};
        PrimitiveRenderer actual,expected;clip(actual);clip(expected);
        check(append_course_flares(queue,fixture,mesh,normalized,true)==1,"Normalized road flare rejected");queue.draw(actual);
        ModelDrawQueue reference;
        reference.append_light_flare(160,120,(100u>>shift)*(4096u>>shift)/4096,4096,0xffffff,992);
        reference.draw(expected);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Original normalized flare radius/projection mismatch");
    }
    {ModelView normalized;normalized.road_projection=true;normalized.translation={32768,0,0};
        put(2,20000);
        check(append_course_flares(queue,fixture,mesh,normalized,true)==0,"Road flare ignored original projection overflow");}
    put(2,1000);
    // Object records use XYZ. Exercise the normalized object-light path,
    // independently specifying the four expected GPF radii.
    put(2,0);put(4,1000);put(10,0);put(12,0xf000);
    for(auto [shift,radius]:{std::pair{0,100},std::pair{1,400},std::pair{2,1600},std::pair{-1,0}}){
        ModelView normalized;normalized.scene_projection=true;normalized.focal=160;
        normalized.near_z=81;normalized.scene_flare_size_shift=shift;normalized.ordering_bucket_size=32;
        PrimitiveRenderer actual,expected;clip(actual);clip(expected);
        check(append_course_flares(queue,fixture,mesh,normalized,false)==1,"Normalized object light rejected");queue.draw(actual);
        ModelDrawQueue reference;reference.append_light_flare(160,120,radius,4096,0xffffff,992);reference.draw(expected);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Original object flare radius/projection mismatch");
    }
    // A kind-3 block still emits light when its surface geometry is omitted.
    fixture.geometry.assign(224,0);fixture.blocks.resize(1);fixture.blocks[0].header=0;fixture.blocks[0].visibility={0xc000};
    // Supply real bounds: a zero-filled box is at the camera and is correctly
    // rejected by the original course frustum pass before flare submission.
    auto word=[&](unsigned at,unsigned n){put(at,n);put(at+2,n>>16);};
    for(unsigned corner=0;corner<4;++corner){word(0x44+corner*8,corner&1?256u:unsigned(-256));word(0x48+corner*8,256000);}
    word(0x64,unsigned(-256));word(0x68,256);
    mesh.flares=200;fixture.blocks[0].meshes[0]=mesh;put(202,1000);put(206,100);put(210,0xf000);put(216,0xffff);put(218,255);
    CourseView cv;cv.sector=0;cv.scene_objects=false;gpu=PrimitiveRenderer{};clip(gpu);
    auto stats=draw_road(gpu,fixture,cv);check(stats.primitives==12 && stats.triangles==18 && gpu.pixel(160,120),"Far-block light lost");
    cv.light_flares=false;gpu=PrimitiveRenderer{};clip(gpu);check(draw_road(gpu,fixture,cv).primitives==0,"Far-block road incorrectly rendered");
    SystemData system(argv[1]);unsigned differences=0;
    for(const char* code:{"highway","shortway","outbahn"}){RaceCourseAssets course(argv[1],system.course_index(code));
        cv={};cv.position=course.grid_origin;cv.position[1]+=0x40000;cv.rotation=matrix_transpose(rotation_yxz(course.grid_angle,0,0));
        PrimitiveRenderer off,on;clip(off);clip(on);course.upload_textures(off);course.upload_textures(on);
        cv.light_flares=false;draw_road(off,course,cv);cv.light_flares=true;auto rendered=draw_road(on,course,cv);
        auto a=off.read_display(0,0,320,240),b=on.read_display(0,0,320,240);unsigned changed=0;
        for(unsigned i=0;i<a.pixels.size();++i)changed+=a.pixels[i]!=b.pixels[i];differences+=changed;
        capture(on,out/(std::string(code)+"-lights.bmp"));capture(off,out/(std::string(code)+"-without.bmp"));
        std::cout<<code<<": "<<changed<<" changed pixels, "<<rendered.primitives<<" primitives\n";
    }
    check(differences>0,"Original night tracks show no light contribution");
    std::cout<<"PASS: original light shape, additive blending, occlusion, facing and kind-3 visibility\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
