#include "course_renderer.hpp"
#include "generated/native/gtmain_scene_strides.h"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
unsigned read(const Bytes& data,std::size_t at){unsigned v=0;for(unsigned i=0;i<4;++i)v|=unsigned(data.at(at+i))<<(8*i);return v;}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned biased=0,unbiased=0,meshes=0;
    for(unsigned id=0;id<system.course_codes.size();++id){RaceCourseAssets course(argv[1],id);
        for(const auto& source:course.scene_meshes){auto decoded=decode_scene_mesh(course,source);unsigned p=0;++meshes;
            for(unsigned group=0;group<8;++group)for(unsigned i=0;i<source.counts[group];++i){
                auto header=read(course.geometry,source.primitives[group]+i*native_scene_strides[group]);
                bool max_depth=(header&0x40000000u)!=0;const auto& primitive=decoded.primitives.at(p++);
                check(primitive.ordering_bias==(max_depth?3072:0),"Original scene OT bias lost");
                check((primitive.words[1]>>31)==unsigned(max_depth),"Scene depth endpoint flag lost");
                (max_depth?biased:unbiased)++;
            }
        }
    }
    {RaceCourseAssets::Object object;object.size=4096;object.scale={4096,4096,4096};object.position={-1,-1,65536};
        CourseView camera;camera.focal=214;
        auto view=scene_object_model_view(object,16,camera);
        check(view.scene_projection && view.rotation==identity_rotation && view.translation==LongVector{-1,-1,4096},"Original scene matrix/negative position rounding");
        check(view.near_z==108 && view.ordering_depth_scale==0.0625 && view.ordering_bucket_size==32,"Scene normalized near/depth units");
        check(view.flare_camera_origin==ShortVector{1,1,-4096} && view.scene_flare_matrix_shift==0 && view.scene_flare_size_shift==4,"Original object-local light camera/scale");
        check(view.backface_mode==ModelBackface::World && view.backface_camera_origin==ShortVector{1,1,-4096},"Original scene backface camera");
        object.size=512;view=scene_object_model_view(object,16,camera);
        check(view.rotation==FixedMatrix{512,0,0,0,512,0,0,0,512} && view.translation==LongVector{-1,-1,4096},"Independent scene size/distance normalization");
        object.position={0,0,65535};view=scene_object_model_view(object,16,camera);
        check(view.rotation==FixedMatrix{1024,0,0,0,1024,0,0,0,1024} && view.translation==LongVector{0,0,8191} && view.ordering_depth_scale==0.03125,"Scene distance exponent boundary");
    }
    RaceCourseAssets fixture(argv[1],0);fixture.geometry.assign(124,0);RaceCourseAssets::Mesh source;
    source.vertices=88;source.vertex_count=3;source.primitives[0]=112;source.counts[0]=1;
    auto put=[&](unsigned at,unsigned value,unsigned bytes){for(unsigned i=0;i<bytes;++i)fixture.geometry.at(at+i)=std::uint8_t(value>>(i*8));};
    for(unsigned axis=0;axis<3;++axis){put(68+axis*2,unsigned(-100),2);put(76+axis*2,100,2);}
    {CourseView camera;ModelView model;model.scene_projection=true;model.focal=camera.focal;model.near_z=81;model.translation={0,0,1000};
        check(classify_scene_object(fixture,source,model,camera)==CourseBlockVisibility::Inside,"Centred scene bounds rejected");
        model.translation={3000,0,1000};
        check(classify_scene_object(fixture,source,model,camera)==CourseBlockVisibility::Outside,"Off-screen scene bounds retained");
        model.translation={0,0,-1000};
        check(classify_scene_object(fixture,source,model,camera)==CourseBlockVisibility::Outside,"Behind-camera scene bounds retained");
        model.translation={0,0,0};
        check(classify_scene_object(fixture,source,model,camera)==CourseBlockVisibility::Clipped,"Crossing scene bounds rejected");
        camera.viewport_width=110;camera.viewport_height=32;camera.center_x=55;camera.center_y=16;camera.focal=55;
        model.focal=55;model.center_x=55;model.center_y=16;model.near_z=28;model.translation={0,0,1000};
        check(classify_scene_object(fixture,source,model,camera)==CourseBlockVisibility::Inside,"Mirror scene bounds rejected");
    }
    const int xyz[3][3]={{-40,-40,100},{40,-40,100},{40,40,100}};
    for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)put(88+i*8+j*2,unsigned(xyz[i][j]),2);
    put(120,0x200000ff,4);
    for(bool biased_face:{false,true}){
        put(112,(1u<<10)|(2u<<20)|(biased_face?0x40000000u:0),4);
        auto red=decode_scene_mesh(fixture,source),green=red;
        green.primitives[0].ordering_bias=0;green.primitives[0].words[3]=0x2000ff00;
        for(auto& v:green.vertices){v.x*=2;v.y*=2;v.z*=2;}
        PrimitiveRenderer renderer;ModelDrawQueue queue;ModelView view;view.focal=100;
        queue.append(red,view);queue.append(green,view);queue.draw(renderer);
        check(renderer.pixel(180,120)==(biased_face?31<<5:31),"Scene bias did not change overlapping surface order");
    }
    check(biased && unbiased,"No mixed scene depth flags exercised");
    std::cout<<"PASS: "<<meshes<<" scene meshes, "<<biased<<" biased and "<<unbiased<<" unbiased surfaces across "<<system.course_codes.size()<<" courses; visible ordering regression\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
