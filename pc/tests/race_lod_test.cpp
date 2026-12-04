#include "race_car_pose.hpp"
#include "race_car_assets.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
extern "C" {
#include "model_lod.h"
int reference_select_lod(ModelLodTable*,int*,int);
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    {
        RaceCarPose pose;CourseView camera;camera.focal=214;
        pose.position={-1,-1,65536};auto view=race_body_model_view(pose,camera,16);
        check(view.rotation==identity_rotation && view.translation==LongVector{-1,-1,4096},"Body minimum exponent and negative position rounding");
        check(view.body_projection && view.near_z==108 && view.ordering_depth_scale==0.0625 && view.ordering_bucket_size==32,"Body normalized projection/ordering units");
        pose.position={0,0,1<<20};view=race_body_model_view(pose,camera,16);
        check(view.rotation==FixedMatrix{512,0,0,0,512,0,0,0,512} && view.translation==LongVector{0,0,8192} && view.ordering_depth_scale==0.5,"Body far-distance exponent");
        pose.position[2]-=1;view=race_body_model_view(pose,camera,16);
        check(view.rotation==FixedMatrix{1024,0,0,0,1024,0,0,0,1024} && view.translation[2]==16383 && view.ordering_depth_scale==0.25,"Body exponent boundary");
        camera.rotation[4]=4095;pose.position={0,16,65536};view=race_body_model_view(pose,camera,16);
        check(view.translation[1]==1,"Body camera Y must negate before Q12 rounding");
    }
    check(argc==2,"Need data");SystemData system(argv[1]);RaceCars cars(argv[1],system);unsigned cases=0,levels=0;
    std::uint32_t random=0x456789ab;
    auto next=[&](){random=random*1664525u+1013904223u;return random;};
    for(unsigned bank=0;bank<2;++bank)for(unsigned id=0;id<cars.car_count();++id){auto car=cars.load(id,bank);
        struct Table{unsigned short count,padding;ModelLod lods[32];} table{};
        table.count=static_cast<unsigned short>(car.model.lods.size());
        for(unsigned i=0;i<table.count;++i)table.lods[i].dist=static_cast<int>(car.model.lods[i].squared_switch_distance);
        auto verify=[&](LongVector relative,int focal,int width=320){
            RaceCarPose pose;pose.position=relative;CourseView camera;camera.focal=focal;camera.viewport_width=width;
            int scale=focal*8192/width,scale_sq=int(std::int64_t(scale)*scale>>12);
            int expected=reference_select_lod(reinterpret_cast<ModelLodTable*>(&table),relative.data(),scale_sq*16);
            for(bool followed:{false,true}){auto result=select_race_car_detail(car.model,pose,camera,followed);
                check(result.body==(expected<0?-1:followed?0:expected),"Body LOD differs from original C");
                if(expected<0)check(result.wheels==-1,"Wheels survived body cutoff");++cases;
            }
        };
        for(int focal:{114,160,214,320,570,900})for(unsigned j=0;j<40;++j){LongVector position;
            for(auto& axis:position)axis=static_cast<int>(next()%0x10000000)-0x8000000;
            verify(position,focal);
        }
        for(unsigned j=0;j<40;++j){LongVector position;for(auto& axis:position)axis=static_cast<int>(next()%0x2000000)-0x1000000;verify(position,55,110);}
        for(const auto& lod:car.model.lods){auto edge=lod.switch_distance&~16383;
            for(int offset:{-16384,-1,0,1,16384})for(int sign:{-1,1})verify({sign*(edge+offset),0,0},160);
        }
    }
    CarModel synthetic;synthetic.lods.resize(1);synthetic.lods[0].squared_switch_distance=0x7fffffffu;
    CourseView camera;camera.focal=16;RaceCarPose pose;int scale=16*8192/320;
    for(int threshold:{0x40000,0x80000,0x100000,0x200000,0x3fffff})for(int side:{-1,0,1}){
        int value=threshold+side;pose.position={int((std::int64_t(value)*scale+11)/12),0,0};
        int expected=value>0x3fffff?-1:value>0x200000?4:value>0x100000?3:value>0x80000?2:value>0x40000?1:0;
        auto result=select_race_car_detail(synthetic,pose,camera,false);
        check(result.body==0 && result.wheels==expected,"Original wheel LOD boundary");if(expected>=0)levels|=1u<<expected;
    }
    check(levels==31,"Not all five wheel LODs exercised");
    synthetic.lods[0].squared_switch_distance=100;camera.focal=160;pose.position={10*16384,0,0};
    check(select_race_car_detail(synthetic,pose,camera,true).body==-1,"Followed car bypassed strict distance cutoff");
    ModelDrawQueue queue;CarPhys unused{};auto stats=append_race_car(queue,synthetic,unused,pose,camera,true);
    check(!stats.primitives && !stats.triangles,"Culled composite car emitted geometry");
    auto car=cars.load(system.car_index("tspnn"),0);pose={};unsigned reduced=0;
    for(int z=0;z<0x1000000;z+=16384){pose.position[2]=z;auto detail=select_race_car_detail(car.model,pose,camera,false);
        if(detail.body>0){check(car.model.lods[detail.body].primitives.size()<car.model.lods[0].primitives.size(),"Far Supra LOD does not reduce geometry");++reduced;}}
    check(reduced>0,"Distance selection never reduced real Supra geometry");
    std::cout<<cases<<" original C body LOD comparisons across 688 models; all wheel boundaries, followed-car cutoff and real geometry reduction passed\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
