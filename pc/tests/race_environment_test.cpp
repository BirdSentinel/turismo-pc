#include "race_car_pose.hpp"
#include "race_car_assets.hpp"
#include "environment_map.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void capture(const Image& image,const std::filesystem::path& path){
    auto* surface=SDL_CreateSurfaceFrom(image.width,image.height,SDL_PIXELFORMAT_ARGB8888,const_cast<std::uint32_t*>(image.pixels.data()),image.width*4);
    check(surface && SDL_SaveBMP(surface,path.string().c_str()),"Reflection capture failed");SDL_DestroySurface(surface);
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output");SystemData system(argv[1]);RaceCars cars(argv[1],system);unsigned materials=0,overlays=0;
    for(unsigned id=0;id<system.course_codes.size();++id){RaceCourseAssets course(argv[1],id);
        auto found=std::find_if(course.texture_entries.begin(),course.texture_entries.end(),[](auto& t){return t.name=="refrect.tim";});
        check(found!=course.texture_entries.end(),"Missing original race reflection texture");
        check(found->page==6 && found->clut==0x7fd3 && found->u==0 && found->v==0,"Original reflection material binding changed");
        auto image=decode_tim(std::span(course.textures).subspan(found->offset));check(image.width==128 && image.height==128,"Reflection texture dimensions");++materials;
    }
    ModelView model_view;model_view.rotation=rotation_yxz(500,-100,30);
    for(unsigned bank=0;bank<2;++bank)for(unsigned id=0;id<cars.car_count();++id){auto car=cars.load(id,bank);
        for(const auto& lod:car.model.lods){auto geometry=environment_geometry(lod,model_view,64,0x26,0x7fd3);
            unsigned expected=0;for(auto& p:lod.primitives)expected+=(p.words[0]&0x10000000u)!=0;
            check(geometry.primitives.size()==lod.primitives.size()+expected,"Missing environment surface");overlays+=expected;
        }
    }
    RaceCarPose pose;CourseView camera;camera.focal=160;
    check(race_environment_level(pose,camera)==64,"Near clean car reflection");
    pose.environment_fade=2048;check(race_environment_level(pose,camera)==40,"Half dirty reflection");
    pose.environment_fade=4096;check(race_environment_level(pose,camera)==0,"Dirty car still reflects");
    pose.environment_fade=0;camera.position={0,0,-655360};check(race_environment_level(pose,camera)==0,"Distance reflection cutoff");
    camera.position={0,0,-327680};check(race_environment_level(pose,camera)==40,"Half-distance reflection");
    pose.environment_fade=2048;check(race_environment_level(pose,camera)==20,"Combined distance and dirt attenuation");
    const auto car_id=system.car_index("tspnn");auto asset=cars.load(car_id,0);CarSlot slot{};
    for(unsigned travel:{0u,1u,150000u,300000u,599999u,600000u,0xffffffffu}){slot.phys.travel=travel;update_race_car_pose(pose,slot,asset.model);
        const auto expected=travel>=600000?4096u:unsigned(std::uint64_t(travel)*4096/600000);
        check(pose.environment_fade==expected,"Original travel-to-reflection fade");
    }
    std::filesystem::path out(argv[2]);std::filesystem::create_directories(out);
    for(const char* code:{"arcade_autumn","arcade_outbahn"}){
        // Resolve an actual supplied day/night course without synthetic materials.
        auto found=std::find(system.course_codes.begin(),system.course_codes.end(),code);
        if(found==system.course_codes.end())throw std::runtime_error(std::string("Missing test course ")+code);
        auto id=unsigned(found-system.course_codes.begin());RaceCourseAssets course(argv[1],id);asset=cars.load(car_id,system.course_car_banks[id]);
        auto render=[&](unsigned fade){PrimitiveRenderer gpu;course.upload_textures(gpu);asset.texture.upload_race_color(gpu,7,0x4014,0,system.course_car_lighting[id]);
            const std::uint32_t background[]={0x60303030,0,320u|(240u<<16)};gpu.submit(background);
            CourseView view;view.position={0,0x10000,-0x90000};view.rotation=matrix_transpose(rotation_yxz(0,-80,0));view.focal=214;
            RaceCarPose p;p.rotation=rotation_yxz(400,0,0);p.environment_fade=fade;
            ModelDrawQueue queue;auto stats=append_race_car_body(queue,asset.model,p,view);queue.draw(gpu);
            check(stats.triangles>0,"Reflection car invisible");return gpu.read_display(0,0,320,240);
        };
        auto clean=render(0),dirty=render(4096);unsigned changed=0;
        for(unsigned i=0;i<clean.pixels.size();++i)changed+=clean.pixels[i]!=dirty.pixels[i];
        check(changed>10,"Original reflection texture has no visible effect");
        capture(clean,out/(std::string(code)+"-clean.bmp"));capture(dirty,out/(std::string(code)+"-dirty.bmp"));
        std::cout<<code<<": "<<changed<<" reflection pixels\n";
    }
    std::cout<<materials<<" course reflection textures, "<<overlays<<" original reflective surfaces, distance/dirt and rendered day/night checks passed\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
