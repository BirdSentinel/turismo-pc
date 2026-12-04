#include "race_car_pose.hpp"
#include "race_car_assets.hpp"
#include <algorithm>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
extern "C" {
void tint_car_palette(unsigned short*,unsigned short*,unsigned char*,unsigned short*);
// Original blend_color16's two GTE multiply/accumulate operations, preserving
// its unsigned MAC readback and subsequent shift, and its bit-15 selection.
int blend_color16(unsigned short a,unsigned short b,short t){
    unsigned result=(t>=2048?b:a)&0x8000;
    for(unsigned channel=0;channel<3;++channel){const unsigned shift=channel*5;
        const int from=(a>>shift)&31,to=(b>>shift)&31;
        result|=(static_cast<unsigned>(from*4096+(to-from)*t)>>12)<<shift;
    }return result&65535;
}
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);RaceCars cars(argv[1],system);
    std::set<std::array<std::uint8_t,4>> lighting;
    for(const auto& course:system.course_car_lighting)for(unsigned bank=0;bank<3;++bank){
        std::array<std::uint8_t,4> sample;std::copy_n(course.begin()+bank*4,4,sample.begin());lighting.insert(sample);
    }
    for(unsigned alpha:{0u,1u,49u,50u,99u,100u})lighting.insert({255,128,64,std::uint8_t(alpha)});
    unsigned palettes=0;
    auto verify=[&](const CarTexture& texture,unsigned color){
        for(auto sample:lighting){auto source=texture.palettes[color];auto mask=texture.tint_mask;std::array<std::uint16_t,256> expected;
            tint_car_palette(expected.data(),source.data(),sample.data(),mask.data());
            check(texture.tinted_palette(color,sample)==expected,"Original C tinted palette mismatch");++palettes;
        }
    };
    for(unsigned bank=0;bank<2;++bank)for(unsigned id=0;id<cars.car_count();++id){auto car=cars.load(id,bank);
        for(unsigned color=0;color<car.texture.palettes.size();++color)verify(car.texture,color);
    }
    CarTexture synthetic;synthetic.palettes.resize(1);
    for(unsigned block=0;block<256;++block){for(unsigned i=0;i<256;++i)synthetic.palettes[0][i]=std::uint16_t(block*256+i);
        for(unsigned mask:{0u,0x5555u,0xffffu}){synthetic.tint_mask.fill(std::uint16_t(mask));verify(synthetic,0);}
    }
    auto car=cars.load(0,0);
    for(const auto& course:system.course_car_lighting){PrimitiveRenderer gpu;
        std::vector<std::uint16_t> sentinel(1024*512,0x1234);gpu.upload(0,0,1024,512,sentinel);
        car.texture.upload_race_color(gpu,7,0x4014,0,course);
        for(unsigned bank=0;bank<3;++bank){auto expected=car.texture.tinted_palette(0,std::span<const std::uint8_t,4>(course.data()+8-bank*4,4));
            for(unsigned i=0;i<256;++i)check(gpu.pixel(320+i%64,256+bank*4+i/64)==expected[i],"Race tint bank upload order");
        }
        check(gpu.pixel(320,268)==0x1234 && gpu.pixel(384,256)==0x1234,"Tint upload crossed slot boundary");
    }
    CarSlot slot{};RaceCarPose pose;
    for(unsigned mode=0;mode<256;++mode){slot.phys.w[0].surface_detail=std::uint8_t(mode);update_race_car_pose(pose,slot,car.model);
        check(pose.light_clut_offset==(mode==0?512u:mode==2?256u:0u),"Original car lighting mode selection");
    }
    CarModel model;model.lods.resize(1);auto& mesh=model.lods[0];mesh.shift=20;
    mesh.vertices={{-100,-100,256,0},{100,-100,256,0},{100,100,256,0},{-100,100,256,0}};
    mesh.bbox_min={-100,-100,256,0};mesh.bbox_max={100,100,256,0};
    ModelPrimitive primitive;primitive.group=5;primitive.vertex_count=4;primitive.vertices={0,1,2,3};primitive.words[3]=0x2c808080;mesh.primitives.push_back(primitive);
    for(unsigned mode=0;mode<4;++mode){slot.phys.w[0].surface_detail=std::uint8_t(mode);update_race_car_pose(pose,slot,car.model);
        pose.rotation=identity_rotation;pose.position={};PrimitiveRenderer gpu;std::uint16_t texel=0x1111;gpu.upload(448,0,1,1,{&texel,1});
        constexpr std::uint16_t colors[]={31,31<<5,31<<10};
        for(unsigned bank=0;bank<3;++bank){std::array<std::uint16_t,256> palette;palette.fill(colors[bank]);gpu.upload(320,256+bank*4,64,4,palette);}
        ModelDrawQueue queue;CourseView camera;append_race_car_body(queue,model,pose,camera);queue.draw(gpu);
        check(gpu.pixel(160,120)==colors[mode==0?2:mode==2?1:0],"Rendered car ignored lighting palette");
    }
    std::cout<<palettes<<" palettes match original C; all 65536 colors, masks, 63 course uploads and 256 surface modes passed\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
