#include "course_renderer.hpp"
#include "course_surface.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned sectors=0,culled=0,far=0,frustum_views=0,frustum_rejected=0;
    {CourseView view;view.focal=100;view.center_x=view.center_y=100;view.viewport_width=view.viewport_height=200;view.margin_x=view.margin_y=0;
        auto planes=course_clip_planes(view);
        check(planes==std::array<ShortVector,4>{{{2896,0,2896},{-2896,0,2896},{0,-2896,2896},{0,2896,2896}}},"Original symmetric Q12 camera planes/native Y direction");
        view.margin_x=48;view.margin_y=32;auto padded=course_clip_planes(view);
        check(padded[0][2]>planes[0][2] && padded[2][2]>planes[2][2] && padded[0][0]<planes[0][0] && -padded[2][1]<-planes[2][1],"Camera margins did not widen clipping frustum");
    }
    {
        RaceCourseAssets boundary(argv[1],0);CourseView camera;
        camera.position={0,0,0};camera.rotation=identity_rotation;camera.focal=214;
        camera.center_x=160;camera.center_y=120;camera.viewport_width=320;camera.viewport_height=240;
        auto at=boundary.blocks[0].header+0x44;
        auto put=[&](std::size_t p,int value){for(unsigned byte=0;byte<4;++byte)boundary.geometry.at(p+byte)=std::uint32_t(value)>>(byte*8);};
        for(int x:{-3064,-3065}){
            for(unsigned k=0;k<4;++k){put(at+k*8,x);put(at+k*8+4,4098);}
            put(at+32,0);put(at+36,0);
            // UNR ratio is 3422: x=-3064 projects to 0, whereas exact
            // rational division gives -1 and incorrectly rejects the box.
            check(classify_course_block(boundary,0,camera)==(x==-3064?CourseBlockVisibility::Inside:CourseBlockVisibility::Outside),"Original UNR visibility boundary differs");
        }
        auto header=boundary.blocks[0].header;put(header+44,0);
        put(header+48,0x100123);put(header+52,0x200456);put(header+56,0x300789);
        camera.position={0x100900,0x200a00,0x300b00};
        auto road=course_block_model_view(boundary,0,camera);
        check(road.backface_mode==ModelBackface::Road && road.backface_camera_origin==ShortVector{9,10,11},
            "Original road eye must follow decoded xyz axis order");
    }
    for(unsigned id=0;id<system.course_codes.size();++id){RaceCourseAssets course(argv[1],id);
        for(unsigned sector=0;sector<course.blocks.size();++sector){auto normal=select_course_visibility(course,sector),zoom=select_course_visibility(course,sector,true);
            check(zoom.geometry_blocks.size()==course.blocks[sector].visibility.size(),"Replay zoom lost visibility entries");check(normal.object_mask==zoom.object_mask,"Replay zoom altered object groups");
            check(normal.flare_blocks==zoom.geometry_blocks && zoom.flare_blocks==normal.flare_blocks,"Visibility lost or duplicated far lights");
            check(normal.geometry_blocks.size()<=zoom.geometry_blocks.size() && zoom.geometry_blocks.size()<=course.blocks.size(),"Invalid original visibility coverage");
            far+=unsigned(zoom.geometry_blocks.size()-normal.geometry_blocks.size());culled+=unsigned(course.blocks.size()-zoom.geometry_blocks.size());++sectors;
        }
        for(bool mirror:{false,true})for(int yaw:{0,1024,2048,3072}){
            CourseView camera;camera.position=course.grid_origin;camera.position[1]+=0x40000;
            camera.rotation=matrix_transpose(rotation_yxz(course.grid_angle+yaw,0,0));
            camera.mirrored=mirror;
            if(mirror){camera.viewport_width=110;camera.viewport_height=32;camera.center_x=55;camera.center_y=16;camera.focal=55;camera.margin_x=camera.margin_y=8;}
            auto selected=select_course_visibility(course,camera);
            auto source=select_course_visibility(course,find_course_sector(course,camera.position));
            check(selected.object_mask==source.object_mask,"Frustum changed original object flags");
            check(selected.clipped_blocks.size()<=64 && selected.flare_blocks.size()<=(mirror?128u:192u),"Frustum batches exceeded source capacity");
            for(auto block:selected.flare_blocks){
                check(std::find(source.flare_blocks.begin(),source.flare_blocks.end(),block)!=source.flare_blocks.end(),"Frustum introduced a block absent from original visibility");
                check(classify_course_block(course,block,camera)!=CourseBlockVisibility::Outside,"Rejected block reached draw queue");
            }
            for(auto block:source.flare_blocks)frustum_rejected+=classify_course_block(course,block,camera)==CourseBlockVisibility::Outside;
            ++frustum_views;
        }
    }
    RaceCourseAssets fixture(argv[1],0);fixture.geometry.assign(48,0);fixture.blocks.resize(3);
    for(unsigned i=0;i<3;++i){fixture.blocks[i].header=i*16;fixture.blocks[i].visibility.clear();}
    fixture.geometry[28]=1;fixture.geometry[44]=128;fixture.blocks[0].visibility={1,0xc002};
    auto normal=select_course_visibility(fixture,0),zoom=select_course_visibility(fixture,0,true);
    check(normal.geometry_blocks==std::vector<unsigned>{1} && zoom.geometry_blocks==std::vector<unsigned>({1,2}),"Original kind-3 road suppression");
    check(normal.object_mask==129 && zoom.object_mask==129,"Far block object flags omitted");
    check(select_course_visibility(fixture,1).geometry_blocks.empty() && select_course_visibility(fixture,1).object_mask==0,"Empty visibility list drew entire course");
    bool rejected=false;try{select_course_visibility(fixture,3);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid camera sector accepted");
    fixture.blocks[0].visibility={3};rejected=false;try{select_course_visibility(fixture,0);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid visible block accepted");
    // Original camera_set_frustum and course_block_matrix boundaries: the
    // matrix shift changes strictly above squared radius/distance 2^46.
    fixture.geometry.assign(64,0);fixture.blocks.resize(1);fixture.blocks[0].header=0;
    auto put=[&](unsigned at,std::int32_t value){for(unsigned b=0;b<4;++b)fixture.geometry[at+b]=std::uint32_t(value)>>(b*8);};
    for(int focal:{55,160,214,570}){
        CourseView camera;camera.focal=focal;const int base=(focal>>1)+1;
        for(unsigned shift=0;shift<7;++shift){
            int boundary=0x800000*(1<<shift);
            put(44,0);put(48,boundary);put(52,0);put(56,0);
            check(course_block_near_z(fixture,0,camera)==base*(1<<shift),"Exact block scale boundary changed");
            auto prepared=course_block_model_view(fixture,0,camera);
            auto diagonal=static_cast<short>(4096>>shift);
            check(prepared.rotation==FixedMatrix{diagonal,0,0,0,diagonal,0,0,0,diagonal} && prepared.translation==LongVector{32768,0,0},"Original normalized road matrix/translation boundary");
            check(prepared.road_projection && prepared.near_z==base && prepared.ordering_depth_scale==(1u<<shift),"Road normalized projection/depth units");
            put(48,boundary+1);
            check(course_block_near_z(fixture,0,camera)==base*(2<<shift),"Block scale above boundary not applied to near plane");
            put(48,0);put(44,boundary+1);
            check(course_block_near_z(fixture,0,camera)==base*(2<<shift),"Block radius omitted from near plane");
            put(44,0);camera.position[2]=-boundary-1;
            check(course_block_near_z(fixture,0,camera)==base*(2<<shift),"Camera position omitted from near plane");
            camera.position={};
        }
    }
    put(44,0);put(48,0);put(52,0);put(56,0);
    {CourseView camera;camera.position={-1,-1,-1};
        check(course_block_model_view(fixture,0,camera).translation==LongVector{1,1,1},"Road camera low-part arithmetic rounding was collapsed into truncating division");}
    fixture.geometry.assign(256,0);fixture.blocks[0].visibility={0};
    auto box=[&](unsigned at,int x0,int x1,int y0,int y1,int z0,int z1){
        put(at,x0);put(at+4,z0);put(at+8,x1);put(at+12,z0);
        put(at+16,x1);put(at+20,z1);put(at+24,x0);put(at+28,z1);put(at+32,y0);put(at+36,y1);
    };
    CourseView frustum;frustum.sector=0;
    box(0x44,-100,100,-100,100,1000,1200);
    check(classify_course_block(fixture,0,frustum)==CourseBlockVisibility::Inside,"Centred box not fully inside");
    box(0x44,-2000,2000,-100,100,1000,1200);
    check(classify_course_block(fixture,0,frustum)==CourseBlockVisibility::Clipped,"Crossing box not marked clipped");
    box(0x44,2000,3000,-100,100,1000,1200);
    check(classify_course_block(fixture,0,frustum)==CourseBlockVisibility::Outside,"Off-screen box retained");
    box(0x44,-100,100,-100,100,-1200,-1000);
    check(classify_course_block(fixture,0,frustum)==CourseBlockVisibility::Outside,"Behind-camera box retained");
    box(0x44,-100,100,-100,100,-1000,1000);
    check(classify_course_block(fixture,0,frustum)==CourseBlockVisibility::Clipped,"Camera-crossing box rejected");
    box(0x44,2000,3000,-100,100,1000,1200);box(0x6c,-100,100,-100,100,1000,1200);
    frustum.mirrored=true;frustum.viewport_width=110;frustum.viewport_height=32;
    frustum.center_x=55;frustum.center_y=16;frustum.focal=55;frustum.margin_x=frustum.margin_y=8;
    check(classify_course_block(fixture,0,frustum)==CourseBlockVisibility::Inside,"Mirror did not use second bounding box");
    fixture.blocks[0].visibility={0xc000};
    check(select_course_visibility(fixture,frustum).flare_blocks.empty(),"Mirror drew original kind-3 flare-only block");
    // Independent inside/clipped batches preserve source order and cap at 64;
    // object masks include even rejected blocks.
    fixture.geometry.assign(3*256,0);fixture.blocks.resize(3);
    for(unsigned i=0;i<3;++i)fixture.blocks[i].header=i*256;
    box(0x44,-100,100,-100,100,1000,1200);
    box(256+0x44,-2000,2000,-100,100,1000,1200);
    box(512+0x44,2000,3000,-100,100,1000,1200);put(512+12,0x100);
    frustum=CourseView{};frustum.sector=0;fixture.blocks[0].visibility={0,2,1};
    auto batches=select_course_visibility(fixture,frustum);
    check(batches.geometry_blocks==std::vector<unsigned>({1,0}) && batches.clipped_blocks==std::vector<unsigned>{1},"Original clipped-before-inside batch order changed");
    check(batches.object_mask==0x100,"Rejected block lost its object mask");
    fixture.blocks[0].visibility.assign(70,0);
    check(select_course_visibility(fixture,frustum).geometry_blocks.size()==64,"Original 64-block batch cap lost");
    fixture.geometry.assign(256,0);fixture.blocks.resize(1);fixture.blocks[0].header=0;fixture.blocks[0].visibility={0};
    RaceCourseAssets::Mesh mesh{};mesh.vertices=176;mesh.vertex_count=3;mesh.counts[0]=1;mesh.primitives[0]=208;
    fixture.blocks[0].meshes={mesh,mesh};
    put(208,(1<<9)|(2<<18));put(212,0x08000000);put(216,0x200000ff);
    // Narrow triangle spans the display centre, entirely in front of the
    // old fixed plane of 16. Test the actual road queue, including mirrors.
    put(176,static_cast<std::uint16_t>(-2));put(180,static_cast<std::uint16_t>(-2));
    put(184,2);put(188,static_cast<std::uint16_t>(-2));put(192,0);put(196,2);
    for(bool mirror:{false,true})for(int focal:{55,160,214}){
        CourseView camera;camera.focal=focal;camera.sector=0;camera.scene_objects=false;
        camera.light_flares=false;camera.billboards=false;camera.mirrored=mirror;
        for(int radius:{0,0x800001}){
            put(44,radius);int plane=((focal>>1)+1)*(radius?2:1);
            for(int offset:{-1,0,1}){
                box(0x44,-512,512,-512,512,(plane+offset)*256,(plane+offset)*256);
                box(0x6c,-512,512,-512,512,(plane+offset)*256,(plane+offset)*256);
                for(unsigned v=0;v<3;++v){unsigned z=plane+offset;fixture.geometry[178+8*v]=z;fixture.geometry[179+8*v]=z>>8;}
                PrimitiveRenderer renderer;auto stats=draw_road(renderer,fixture,camera);
                check(stats.triangles==(offset<0?0u:1u),"Road queue ignored camera/block near plane");
                check((renderer.pixel(160,120)!=0)==(offset>=0),"Near-plane road visibility mismatch");
            }
        }
    }
    check(culled && far,"No nonvisible/distant blocks tested");
    check(frustum_rejected>0,"Original course bounds never rejected a block");
    std::cout<<"PASS: "<<sectors<<" original visibility lists across "<<system.course_codes.size()<<" courses, "<<culled<<" absent blocks and "<<far<<" flare-only entries; "<<frustum_views<<" camera views, "<<frustum_rejected<<" frustum rejections; object masks, clipped batch order, capacity and mirror bounds\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
