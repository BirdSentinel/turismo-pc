#include "course_renderer.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace turismo;
static std::array<std::uint8_t,4> parameters;
extern "C" {
alignas(4) char g_gtmain_hud_time_and_fog_buf[48+4192*2];
int course_info_by_index(int){return int(reinterpret_cast<std::uintptr_t>(parameters.data()));}
void build_course_fog_lut(int);
}
static void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned curves=0,images=0,road_billboards=0,scene_billboards=0,exempt_billboards=0;
    auto verify=[&](unsigned index){
        parameters=system.course_fog_parameters.at(index);
        std::memset(g_gtmain_hud_time_and_fog_buf,0xcd,sizeof(g_gtmain_hud_time_and_fog_buf));
        build_course_fog_lut(0);auto lut=system.course_fog(index);
        check(std::memcmp(lut.data(),g_gtmain_hud_time_and_fog_buf+48,lut.size()*2)==0,"Original C fog LUT mismatch");++curves;
    };
    for(unsigned i=0;i<system.course_codes.size();++i){verify(i);
        RaceCourseAssets course(argv[1],i);check(course.fog==system.course_fog(i),"Course fog not loaded");
        auto word=[&](std::size_t p){unsigned value=0;for(unsigned b=0;b<4;++b)value|=unsigned(course.geometry.at(p+b))<<(b*8);return value;};
        auto billboards=[&](const RaceCourseAssets::Mesh& source,bool road){
            CarModelLod decoded;append_course_billboards(decoded,course,source,256,road);
            check(decoded.primitives.size()==source.billboard_count,"Billboard count mismatch");
            for(unsigned j=0;j<source.billboard_count;++j){
                const bool enabled=road || !(word(source.billboards+j*28+4)&0x10000);
                check(decoded.primitives[j].course_fog==enabled,"Billboard fog exemption lost");
                check(decoded.primitives[j].average_depth,"Billboard fog must use mean depth");
                if(!enabled)++exempt_billboards;
            }
            (road?road_billboards:scene_billboards)+=source.billboard_count;
        };
        for(const auto& block:course.blocks)for(const auto& mesh:block.meshes){auto decoded=decode_road_mesh(course,mesh);unsigned index=0;
            constexpr unsigned stride[]={12,12,20,24,12,12,20,24};
            for(unsigned g=0;g<8;++g)for(unsigned j=0;j<mesh.counts[g];++j)
                check(decoded.primitives.at(index++).course_fog==!(word(mesh.primitives[g]+j*stride[g]+4)&0x08000000),"Road fog exemption lost");
            billboards(mesh,true);
        }
        for(const auto& mesh:course.scene_meshes)billboards(mesh,false);
    }
    for(unsigned flag:{0u,128u})for(unsigned start:{0u,1u,128u,255u})
    for(unsigned end:{0u,1u,128u,255u})for(unsigned level:{0u,1u,127u,255u}){
        system.course_fog_parameters.push_back({std::uint8_t(flag),std::uint8_t(start),std::uint8_t(end),std::uint8_t(level)});
        verify(unsigned(system.course_fog_parameters.size()-1));
    }
    for(unsigned group=0;group<8;++group)for(unsigned amount:{0u,1u,127u,255u})for(bool enabled:{false,true}){
        CarModelLod mesh;mesh.vertices={{-100,-100,256,0},{100,-100,256,0},{100,100,256,0},{-100,100,256,0}};
        ModelPrimitive p;p.group=group;p.vertex_count=(group&1)?4:3;p.vertices={0,1,2,3};p.course_fog=enabled;
        p.words[3]=0x00f1a37f;p.words[1]=0x80000000u;p.ordering_bias=3072;
        unsigned extra=(group&4)?7:4;p.words[extra]=0x0080d0f0;p.words[extra+1]=0x00e09060;p.words[extra+2]=0x0030c0a0;
        if(group&4){p.texture_override=true;p.texture_page=256+8;p.texture_clut=0;p.words[4]=p.words[5]=p.words[6]=0;}
        mesh.primitives.push_back(p);auto reference=mesh;reference.primitives[0].course_fog=false;
        if(enabled){for(unsigned index:{3u,extra,extra+1,extra+2}){
            if(!(group&2) && index!=3)continue;
            auto& rgb=reference.primitives[0].words[index];unsigned corrected=0;
            for(unsigned channel=0;channel<3;++channel)corrected|=((((rgb>>(channel*8))&255)*(4096-amount))/4096)<<(channel*8);
            rgb=corrected;
        }}
        std::array<std::uint16_t,4192> lut{};lut[8]=std::uint16_t(amount);
        ModelView view;view.focal=160;view.course_fog=&lut;view.ordering_bias=512;
        PrimitiveRenderer actual,expected;std::uint16_t white=0x7fff;actual.upload(512,0,1,1,{&white,1});expected.upload(512,0,1,1,{&white,1});
        draw_model_body(actual,mesh,view);draw_model_body(expected,reference,view);
        auto a=actual.read_display(0,0,320,240),b=expected.read_display(0,0,320,240);
        check(a.pixels==b.pixels,"Fog shaded primitive pixels mismatch");
        check(actual.pixel(160,130)!=0,"Fog fixture invisible");++images;
        // Matrix normalization changes camera-space units, not fog distance.
        // Halve every coordinate while retaining the same screen projection.
        for(auto& vertex:mesh.vertices){vertex.x/=2;vertex.y/=2;vertex.z/=2;}
        view.ordering_depth_scale=2;
        PrimitiveRenderer normalized;normalized.upload(512,0,1,1,{&white,1});
        draw_model_body(normalized,mesh,view);
        check(normalized.read_display(0,0,320,240).pixels==b.pixels,"Normalized road depth changed fog");++images;
    }
    RaceCourseAssets fixture(argv[1],0);fixture.road_materials=32;fixture.road_material_count=4;
    for(bool road:{false,true})for(unsigned flags=0;flags<4;++flags){
        fixture.geometry.assign(160,0);
        auto put=[&](unsigned at,unsigned value){for(unsigned b=0;b<4;++b)fixture.geometry.at(at+b)=std::uint8_t(value>>(b*8));};
        put(0,road?1024u<<16:0xffb00000u);put(4,(flags<<16)|(road?0xffb0u:1024u));
        put(8,(160u<<16)|400u);put(12,0x2cf1a37f);put(20,0x01080000);
        for(unsigned j=0;j<4;++j)put(32+j*32+8,0x01080000);
        RaceCourseAssets::Mesh source;source.billboard_count=1;
        CarModelLod decoded;append_course_billboards(decoded,fixture,source,256,road);
        auto reference=decoded;reference.primitives[0].course_fog=false;
        if(road || !(flags&1))reference.primitives[0].words[3]=0x2ce19877;
        // The four corners straddle different buckets. Only the original
        // mean-depth bucket is nonzero, exposing accidental min/max selection.
        std::array<std::uint16_t,4192> lut{};lut[32]=255;
        ModelView view;view.focal=160;view.course_fog=&lut;view.ordering_bias=512;
        PrimitiveRenderer actual,expected;std::uint16_t white=0x7fff;
        actual.upload(512,0,1,1,{&white,1});expected.upload(512,0,1,1,{&white,1});
        draw_model_body(actual,decoded,view);draw_model_body(expected,reference,view);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Original billboard fog pixels mismatch");
        check(actual.pixel(160,120)!=0,"Billboard fog fixture invisible");++images;
    }
    std::cout<<curves<<" original C curves, "<<images<<" pixel comparisons, "<<road_billboards<<" road and "<<scene_billboards<<" scene billboards ("<<exempt_billboards<<" exempt) passed\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
