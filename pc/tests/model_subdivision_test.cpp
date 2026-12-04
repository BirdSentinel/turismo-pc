#include "model_renderer.hpp"
#include "environment_map.hpp"
#include "race_car_pose.hpp"
#include "race_car_assets.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    std::vector<std::uint16_t> texture(64*64);
    for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x)texture[y*64+x]=1+x%30|((1+y%30)<<5);
    auto render=[&](const CarModelLod& mesh, bool subdivide,bool scene=false,bool clipped=false,bool road=false){
        PrimitiveRenderer gpu;gpu.upload(704,0,64,64,texture);
        ModelView view;view.focal=100;view.near_z=51;view.body_projection=!scene && !road;view.scene_projection=scene;view.road_projection=road;
        view.model_subdivision=subdivide && !scene && !road;view.scene_subdivision=subdivide && scene;view.road_subdivision=subdivide && road;
        if(clipped)view.clipped_texture_subdivision=road?ClippedTextureSubdivision::Road:scene?ClippedTextureSubdivision::Scene:ClippedTextureSubdivision::Body;
        auto stats=draw_model_body(gpu,mesh,view);
        return std::pair{stats,gpu.read_display(0,0,320,240)};
    };
    auto render_road=[&](CarModelLod mesh){
        for(auto& primitive:mesh.primitives)primitive.texture_area_threshold=0;
        return render(mesh,false,false,true,true);
    };
    for(unsigned count:{3u,4u}){
        CarModelLod mesh;mesh.normals={{0,0,4096,0}};
        mesh.vertices=count==3?std::vector<ModelVector>{{0,0,100,0},{40,0,100,0},{0,20,100,0}}:
            std::vector<ModelVector>{{0,0,100,0},{28,0,100,0},{28,28,100,0},{0,28,100,0}};
        ModelPrimitive p;p.group=count==3?4:5;p.vertex_count=count;p.vertices={0,1,2,3};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;
        p.words[4]=0;p.words[5]=count==3?40:28;p.words[6]=count==3?20<<8:(28|(28<<8))|(28u<<24);
        mesh.primitives={p};
        auto plain=render(mesh,false),split=render(mesh,true);
        check(split.first.triangles==(count==3?4u:8u),"Original model subdivision threshold/topology");
        check(split.second.pixels==plain.second.pixels,"Model subdivision changed affine texture coverage");
        auto scene_split=render(mesh,true,true);
        check(scene_split.first.triangles==(count==3?4u:12u),"Original scene subdivision threshold/shortcut");
        check(scene_split.second.pixels==plain.second.pixels,"Scene subdivision changed patterned affine UV coverage");
        CarModel car;car.lods={mesh};car.lods[0].shift=20;
        car.lods[0].bbox_min={0,0,100,0};car.lods[0].bbox_max={40,28,100,0};
        CourseView camera;camera.focal=100;RaceCarPose pose;pose.environment_fade=4096;
        ModelDrawQueue race_queue;
        check(append_race_car_body(race_queue,car,pose,camera).triangles==split.first.triangles,
            "Race body caller failed to enable original model subdivision");
        // Model FT4 never uses the road's six-packet shortcut, even when
        // its total projected area is between 1568 and 3135.
        mesh.primitives[0].words[0]=0x10000000;
        ModelView environment;
        auto layered=environment_geometry(mesh,environment,64,0x10b,0,0,0);
        auto combined=render(layered,true);
        check(combined.first.triangles==split.first.triangles+count-2,"Environment overlay was recursively subdivided");
        mesh.primitives[0].words[0]=0;
        mesh.vertices[1].x=count==3?39:27;
        if(count==4)mesh.vertices[2].x=27;
        check(render(mesh,true).first.triangles==count-2,"Model subdivided below original threshold");
        check(render(mesh,true,true).first.triangles==count-2,"Scene subdivided below original threshold");
        mesh.primitives[0].average_depth=true;
        mesh.vertices[1].x=80;
        if(count==4)mesh.vertices[2].x=80;
        check(render(mesh,true,true).first.triangles==count-2,"Direct billboard incorrectly subdivided");
    }
    {
        // A slanted triangle changes affine UV interpolation when split.
        // These are the original midpoint packets in central/2/1/0 order,
        // with independently specified projected positions and half UVs.
        CarModelLod mesh;mesh.vertices={{0,0,100,0},{80,0,200,0},{0,40,200,0}};
        ModelPrimitive p;p.group=4;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;p.words[5]=40;p.words[6]=20<<8;mesh.primitives={p};
        const int points[][4]={{160,120,0,0},{200,120,40,0},{160,100,0,20},
            {186,120,20,0},{180,110,20,10},{160,106,0,10}};
        PrimitiveRenderer expected;expected.upload(704,0,64,64,texture);
        for(auto triangle:std::array<std::array<unsigned,3>,4>{{{4,3,5},{5,2,4},{4,1,3},{3,0,5}}}){
            std::vector<std::uint32_t> packet{0x24808080};
            for(unsigned k=0;k<3;++k){const auto& v=points[triangle[k]];
                packet.push_back(unsigned(v[0])|(unsigned(v[1])<<16));
                packet.push_back(unsigned(v[2])|(unsigned(v[3])<<8)|(k==1?0x010b0000u:0));
            }
            expected.submit(packet);
        }
        auto split=render(mesh,true),plain=render(mesh,false);
        check(split.first.triangles==4,"Slanted triangle subdivision topology");
        check(split.second.pixels==expected.read_display(0,0,320,240).pixels,"Slanted model differs from original midpoint packets");
        check(split.second.pixels!=plain.second.pixels,"Slanted fixture failed to expose missing subdivision");
        check(render(mesh,true,true).second.pixels==split.second.pixels,"Scene midpoint packets differ from original FT3 model path");
    }
    {
        CarModelLod mesh;mesh.vertices={{0,0,100,0},{96,0,100,0},{0,48,100,0}};
        ModelPrimitive p;p.group=4;p.vertex_count=3;p.vertices={0,1,2,3};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;mesh.primitives={p};
        check(render(mesh,true).first.triangles==16,"Unclipped triangle recursion equality");
        check(render(mesh,false,false,true).first.triangles==4,"Clipped FT3 must stop at exactly 1152 child area");
        mesh.vertices={{0,0,100,0},{64,0,100,0},{64,64,100,0},{0,64,100,0}};
        mesh.primitives[0].group=5;mesh.primitives[0].vertex_count=4;
        check(render(mesh,true).first.triangles==32,"Unclipped quad recursion equality");
        check(render(mesh,false,false,true).first.triangles==8,"Clipped FT4 must stop at exactly 2048 child area");
        check(render(mesh,false,true,true).first.triangles==8 && render_road(mesh).first.triangles==8,"Clipped scene/road quad recursion equality");
        mesh.vertices={{0,0,100,0},{28,0,100,0},{28,28,100,0},{0,28,100,0}};
        check(render(mesh,false,true,true).first.triangles==2,"Clipped scene quad split below its distinct 2048 entry threshold");
        check(render_road(mesh).first.triangles==8,"Clipped road quad must split at 1568 and bypass the six-packet shortcut");
        mesh.vertices={{0,0,100,0},{32,0,100,0},{32,32,100,0},{0,32,100,0}};
        check(render(mesh,false,true,true).first.triangles==8,"Clipped scene quad failed to split at 2048");
        mesh.vertices={{-10,-10,-100,0},{10,-10,51,0},{0,10,51,0}};mesh.primitives={p};
        check(render(mesh,false,false,true).first.triangles==0,"Original near-plane depth-budget rejection missing");
        mesh.vertices={{-200,0,100,0},{-180,0,100,0},{-180,30,100,0}};
        check(render(mesh,false,false,true).first.triangles==0,"Shared off-screen outcode not rejected");
    }
    {
        // Only corner zero remains unprojectable after each split. The
        // original emits the other three children at each of six levels,
        // plus any non-collinear projected outer-edge filler, then drops
        // that final failing corner. Build that explicit packet sequence;
        // integer rational projection here is independent of the UNR helper.
        CarModelLod mesh;mesh.vertices={{0,0,50,0},{64,0,114,0},{0,64,114,0}};
        ModelPrimitive p;p.group=4;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;p.words[5]=32;p.words[6]=32<<8;mesh.primitives={p};
        PrimitiveRenderer expected;expected.upload(704,0,64,64,texture);unsigned packets=0;
        for(unsigned level=0;level<6;++level){
            int edge=64>>level,half=edge>>1;
            const int local[][3]={{edge,0,50+edge},{0,edge,50+edge},{half,0,50+half},
                {half,half,50+edge},{0,half,50+half}};
            int points[5][4];for(unsigned i=0;i<5;++i){auto& v=local[i];
                points[i][0]=160+100*v[0]/v[2];points[i][1]=120-(100*v[1]+v[2]-1)/v[2];
                points[i][2]=v[0]>>1;points[i][3]=v[1]>>1;
            }
            unsigned index=0;
            for(auto tri:std::array<std::array<unsigned,3>,4>{{{1,3,0},{3,2,4},{4,1,3},{3,0,2}}}){
                const auto& a=points[tri[0]];const auto& b=points[tri[1]];const auto& c=points[tri[2]];
                int area=(b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0]);
                if(index++==0 && !area)continue;
                std::vector<std::uint32_t> packet{0x24808080};
                for(unsigned k=0;k<3;++k){const auto& v=points[tri[k]];
                    packet.push_back(unsigned(v[0])|(unsigned(v[1])<<16));
                    packet.push_back(unsigned(v[2])|(unsigned(v[3])<<8)|(k==1?0x010b0000u:0));
                }
                expected.submit(packet);++packets;
            }
        }
        auto actual=render(mesh,false,false,true);
        check(actual.first.triangles==packets,"Near-plane subdivision depth/filler packet count");
        check(actual.second.pixels==expected.read_display(0,0,320,240).pixels,"Near-plane subdivision differs from six-level original packet sequence");
        for(auto other:{render(mesh,false,true,true),render_road(mesh)})
            check(other.first.triangles==packets && other.second.pixels==actual.second.pixels,"Near-plane scene/road triangle differs from original packets");
    }
    {
        // The z=50+x+y plane leaves only corner zero unprojectable. Its
        // other three child quads are below the recursion threshold. Verify
        // every original quad diagonal, edge filler and depth-limit decision.
        CarModelLod mesh;mesh.vertices={{0,0,50,0},{64,0,114,0},{64,64,178,0},{0,64,114,0}};
        ModelPrimitive p;p.group=5;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;p.words[5]=32;p.words[6]=32|(32<<8)|(32u<<24);mesh.primitives={p};
        PrimitiveRenderer expected;expected.upload(704,0,64,64,texture);unsigned packets=0;
        for(unsigned level=0;level<6;++level){
            int edge=64>>level,half=edge>>1;
            const int local[][2]={{0,0},{edge,0},{edge,edge},{0,edge},{half,half},
                {half,0},{edge,half},{half,edge},{0,half}};
            int points[9][4];for(unsigned i=0;i<9;++i){auto& v=local[i];int z=50+v[0]+v[1];
                points[i][0]=160+100*v[0]/z;points[i][1]=120-(100*v[1]+z-1)/z;
                points[i][2]=v[0]>>1;points[i][3]=v[1]>>1;
            }
            unsigned index=0;
            for(auto tri:std::array<std::array<unsigned,3>,8>{{{1,2,6},{2,3,7},
                {3,7,8},{7,8,4},{7,2,4},{2,4,6},{1,5,6},{5,6,4}}}){
                const auto& a=points[tri[0]];const auto& b=points[tri[1]];const auto& c=points[tri[2]];
                int area=(b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0]);
                if(index++<2 && !area)continue;
                std::vector<std::uint32_t> packet{0x24808080};
                for(unsigned k=0;k<3;++k){const auto& v=points[tri[k]];
                    packet.push_back(unsigned(v[0])|(unsigned(v[1])<<16));
                    packet.push_back(unsigned(v[2])|(unsigned(v[3])<<8)|(k==1?0x010b0000u:0));
                }
                expected.submit(packet);++packets;
            }
        }
        auto actual=render(mesh,false,false,true);
        auto reference=expected.read_display(0,0,320,240);
        check(actual.first.triangles==packets,"Near-plane quad subdivision packet count");
        check(actual.second.pixels==reference.pixels,"Near-plane quad differs from explicit original packet sequence");
        for(auto other:{render(mesh,false,true,true),render_road(mesh)})
            check(other.first.triangles==packets && other.second.pixels==reference.pixels,"Near-plane scene/road quad differs from original packets");
        CarModel car;car.lods={mesh};car.lods[0].shift=20;car.lods[0].bbox_min={0,0,50,0};car.lods[0].bbox_max={64,64,178,0};
        CourseView camera;camera.focal=100;RaceCarPose pose;pose.environment_fade=4096;
        ModelDrawQueue queue;auto stats=append_race_car_body(queue,car,pose,camera);
        PrimitiveRenderer gpu;gpu.upload(704,0,64,64,texture);queue.draw(gpu);
        check(stats.triangles==packets && gpu.read_display(0,0,320,240).pixels==reference.pixels,
            "Clipped race body caller differs from original quad subdivision");
    }
    {
        // The clipped road routine selects its material and fog color once
        // before subdividing. New vertices must inherit both, not reselect
        // the near material or apply fog again at each recursion level.
        CarModelLod mesh;mesh.vertices={{0,0,50,0},{64,0,114,0},{0,64,114,0}};
        ModelPrimitive p;p.group=4;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;p.texture_area_threshold=65535;p.course_fog=true;
        p.far_texture={16|(16<<8),(48|(16<<8))|0x010b0000u,16|(48<<8)};mesh.primitives={p};
        auto reference=mesh;auto& rp=reference.primitives[0];rp.words[3]=0x404040;rp.course_fog=false;rp.texture_area_threshold=0;
        for(unsigned i=0;i<3;++i)rp.words[4+i]=p.far_texture[i]&65535;
        std::array<std::uint16_t,4192> fog;fog.fill(2048);
        ModelView view;view.focal=100;view.near_z=51;view.road_projection=true;view.course_fog=&fog;
        view.clipped_texture_subdivision=ClippedTextureSubdivision::Road;
        PrimitiveRenderer actual,expected;actual.upload(704,0,64,64,texture);expected.upload(704,0,64,64,texture);
        auto a=draw_model_body(actual,mesh,view),b=draw_model_body(expected,reference,view);
        check(a.triangles==b.triangles && a.triangles>=18,"Clipped road material fixture did not subdivide");
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,
            "Clipped road subdivision lost selected far UVs or inherited fog color");
    }
    check(argc==3,"Need data and output paths");
    SystemData system(argv[1]);RaceCars cars(argv[1],system);unsigned cases=0,changed=0;
    for(unsigned bank=0;bank<2;++bank)for(unsigned id=0;id<cars.car_count();++id){
        auto car=cars.load(id,bank);
        for(int angle:{0,512,1024,2048}){
            RaceCarPose pose;pose.position={0,-0x8000,0x60000};pose.rotation=rotation_yxz(angle,128,0);pose.environment_fade=4096;
            CourseView camera;camera.focal=214;
            auto view=race_body_model_view(pose,camera,car.model.lods[0].shift);
            ModelDrawQueue unsplit,actual;
            auto old=unsplit.append(car.model.lods[0],view);
            auto split=append_race_car_body(actual,car.model,pose,camera);
            check(split.triangles>0,"Original car body disappeared with subdivision");
            changed+=split.triangles!=old.triangles;++cases;
            if(bank==0 && id==system.car_index("tspnn") && angle==512){
                PrimitiveRenderer gpu;car.texture.upload_color(gpu,7,0x4014,0);actual.draw(gpu);
                auto image=gpu.read_display(0,0,320,240);unsigned lit=0;
                for(auto pixel:image.pixels)lit+=(pixel&0xffffff)!=0;
                check(lit>100,"Subdivided Supra texture is missing");
                std::filesystem::path out(argv[2]);std::filesystem::create_directories(out);
                auto* surface=SDL_CreateSurfaceFrom(320,240,SDL_PIXELFORMAT_ARGB8888,image.pixels.data(),320*4);
                check(surface && SDL_SaveBMP(surface,(out/"supra-subdivision.bmp").string().c_str()),"Save subdivision capture");
                SDL_DestroySurface(surface);
            }
        }
    }
    check(changed>0,"Original models never exercised subdivision");
    std::cout<<"PASS: original model/scene FT3/FT4 thresholds, patterned coverage, slanted midpoint packets, direct overlays; "
        <<cases<<" original car poses, "<<changed<<" with subdivision changes\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
