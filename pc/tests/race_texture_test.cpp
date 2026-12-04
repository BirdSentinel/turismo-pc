#include "race_car_pose.hpp"
#include "course_renderer.hpp"
#include "course_surface.hpp"
#include <iostream>
#include <cmath>
#include <stdexcept>
using namespace turismo;
namespace {PrimitiveRenderer* original_texture_target=nullptr;}
extern "C" {
void* reference_course_lz77_decompress(unsigned char*,unsigned char*,int);
void* course_fixup_header_lists(char*);
char* course_fixup_block_mesh(char*);
void* course_skip_wall_edges(int*);
unsigned int* course_fixup_surface_grid(void*,void*);
void* course_skip_vis_list(unsigned short*);
char* tim_upload_clut(void*,char*,int*);
char* tim_upload_pixels(void*,char*,int*);
void LoadImage(unsigned short* rect,void* data){
    original_texture_target->upload(rect[0],rect[1],rect[2],rect[3],
        {static_cast<const std::uint16_t*>(data),std::size_t(rect[2])*rect[3]});
}
void DrawSync(int){}
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
unsigned read(const Bytes& b,std::size_t p,unsigned n){unsigned out=0;for(unsigned i=0;i<n;++i)out|=unsigned(b.at(p+i))<<(8*i);return out;}
bool overlap(unsigned x,unsigned y,unsigned w,unsigned h,unsigned bx,unsigned by,unsigned bw,unsigned bh){return x<bx+bw && bx<x+w && y<by+bh && by<y+h;}
int main(int argc,char** argv){try{
    check(argc>=2,"Need data path");SystemData system(argv[1]);unsigned old_overlap=0;
    if(argc>2){auto request=resolve_race(system,{});RaceCourseAssets course(argv[1],argc>3?system.course_index(argv[3]):request.course_id);
        auto sector=find_course_sector(course,course.grid_origin);std::cout<<"GRID sector "<<sector<<" visible ";for(auto entry:course.blocks[sector].visibility)std::cout<<(entry&0x3fff)<<":"<<(entry>>14)<<" ";std::cout<<'\n';
        std::filesystem::create_directories(argv[2]);unsigned image_index=0;
        for(auto& texture:course.texture_entries){
            if(argc<=3 && texture.name.find("douro")==std::string::npos && texture.name.find("testline")==std::string::npos && texture.name.find("way")==std::string::npos)continue;
            auto image=decode_tim(std::span(course.textures).subspan(texture.offset));
            if(texture.name=="1way.tim"){
                auto at=texture.offset+8;unsigned size=read(course.textures,at,4),w=read(course.textures,at+8,2),h=read(course.textures,at+10,2);
                std::cout<<"ROAD TIM palette "<<w<<"x"<<h<<" colors";
                for(unsigned n=0;n<w*h;++n)std::cout<<" "<<std::hex<<read(course.textures,at+12+n*2,2);
                std::cout<<std::dec<<"\n";
                at+=size;unsigned words=read(course.textures,at+8,2)*read(course.textures,at+10,2);std::array<unsigned,16> counts{};
                for(unsigned n=0;n<words;++n){auto value=read(course.textures,at+12+n*2,2);for(unsigned shift=0;shift<16;shift+=4)++counts[(value>>shift)&15];}
                std::cout<<"ROAD TIM nibble frequencies";for(auto count:counts)std::cout<<" "<<count;std::cout<<"\n";
            }
            auto* surface=SDL_CreateSurfaceFrom(image.width,image.height,SDL_PIXELFORMAT_ARGB8888,image.pixels.data(),image.width*4);
            auto path=std::filesystem::path(argv[2])/(std::to_string(image_index++)+".bmp");
            check(surface && SDL_SaveBMP(surface,path.string().c_str()),"Save diagnostic texture");SDL_DestroySurface(surface);
            std::cout<<path.string()<<" "<<texture.name<<'\n';
            PrimitiveRenderer gpu;course.upload_textures(gpu);
            std::uint32_t mode=0xe1000000u|texture.page;gpu.submit({&mode,1});
            std::uint32_t sprite[]={0x65808080,0,texture.u|(texture.v<<8)|(texture.clut<<16),unsigned(image.width)|(unsigned(image.height)<<16)};gpu.submit(sprite);
            auto rendered=gpu.read_display(0,0,image.width,image.height);unsigned differences=0;
            for(unsigned k=0;k<image.pixels.size();++k)if((image.pixels[k]&0xffffff)!=(rendered.pixels[k]&0xffffff))++differences;
            std::cout<<"atlas differences "<<differences<<'\n';
            surface=SDL_CreateSurfaceFrom(rendered.width,rendered.height,SDL_PIXELFORMAT_ARGB8888,rendered.pixels.data(),rendered.width*4);
            auto gpu_path=path.parent_path()/("gpu-"+path.filename().string());check(surface && SDL_SaveBMP(surface,gpu_path.string().c_str()),"Save atlas texture");SDL_DestroySurface(surface);
        }
        for(auto& texture:course.texture_entries)std::cout<<texture.name<<" page "<<texture.page<<" clut "<<texture.clut<<" uv "<<texture.u<<","<<texture.v<<'\n';
        for(unsigned i=0;i<course.road_material_count;++i){auto p=course.road_materials+i*32;
            std::cout<<"material "<<i<<" ";for(unsigned j=0;j<8;++j)std::cout<<std::hex<<read(course.geometry,p+j*4,4)<<" ";std::cout<<std::dec<<'\n';
        }
        for(unsigned layer=0;layer<3;++layer){PrimitiveRenderer gpu;course.upload_textures(gpu);const std::uint32_t clip=0xe4000000u|319|(239<<10);gpu.submit({&clip,1});
            CourseView view;view.position=course.grid_origin;view.position[1]+=0x40000;view.rotation=matrix_transpose(rotation_yxz(course.grid_angle,0,0));view.scene_objects=layer!=0;view.road_surface=layer!=1;view.billboards=false;
            draw_road(gpu,course,view);auto rendered=gpu.read_display(0,0,320,240);auto* surface=SDL_CreateSurfaceFrom(320,240,SDL_PIXELFORMAT_ARGB8888,rendered.pixels.data(),320*4);
            auto path=std::filesystem::path(argv[2])/("layer-"+std::to_string(layer)+".bmp");check(surface && SDL_SaveBMP(surface,path.string().c_str()),"Save layer");SDL_DestroySurface(surface);
        }
        if(argc>3){
            PrimitiveRenderer gpu;course.upload_textures(gpu);const std::uint32_t clip0=0xe3000000u|300|(120<<10),clip1=0xe4000000u|300|(120<<10);gpu.submit({&clip0,1});gpu.submit({&clip1,1});
            CourseView view;view.position=course.grid_origin;view.position[1]+=0x40000;view.rotation=matrix_transpose(rotation_yxz(course.grid_angle,0,0));
            auto visibility=select_course_visibility(course,find_course_sector(course,view.position));
            for(unsigned group=0;group<33;++group){if(group<32 && !(visibility.object_mask&(1u<<group)))continue;
                unsigned object_index=0;for(const auto& object:course.objects[group]){auto idx=object_index++;LongVector delta;
                    for(unsigned j=0;j<3;++j)delta[j]=object.position[j]-view.position[j];
                    const auto& lods=course.models.at(object.model);auto level=select_scene_lod(lods,delta,object.size,view.focal);if(level<0 || lods[level].mesh_index<0)continue;
                    auto mesh=decode_scene_mesh(course,course.scene_meshes.at(lods[level].mesh_index));
                    auto rotation=rotation_yxz(object.angles[1],object.angles[0],object.angles[2]);
                    for(unsigned row=0;row<3;++row)for(unsigned col=0;col<3;++col)rotation[row*3+col]=std::int16_t(std::clamp((int(rotation[row*3+col])*object.scale[row])>>12,-32768,32767));
                    ModelView mv;mv.rotation=matrix_multiply(view.rotation,rotation);mv.focal=view.focal;mv.center_y=view.center_y;
                    for(auto& d:delta)d/=256;mv.translation=rotate_long(view.rotation,delta);
                    auto unit=std::ldexp(double(object.size),int(mesh.shift)-32);mv.vertex_scale={unit,unit,unit};
                    auto primitives=mesh.primitives;mesh.primitives.resize(1);
                    for(unsigned i=0;i<primitives.size();++i){mesh.primitives[0]=primitives[i];const std::uint32_t clear[]={0x60000000,300|(120<<16),1|(1<<16)};gpu.submit(clear);draw_model_body(gpu,mesh,mv);
                        if(gpu.pixel(300,120)){std::cout<<"SCENE group "<<group<<" object "<<idx<<" model "<<object.model<<" lod "<<level<<" mesh "<<lods[level].mesh_index<<" primitive "<<i<<" color "<<std::hex<<gpu.pixel(300,120)<<" flags "<<primitives[i].words[0]<<" "<<primitives[i].words[1]<<std::dec<<" scale "<<unit<<" pos "<<mv.translation[0]<<","<<mv.translation[1]<<","<<mv.translation[2]<<"\n";
                            for(unsigned j=0;j<primitives[i].vertex_count;++j){auto v=mesh.vertices[primitives[i].vertices[j]];std::cout<<" local "<<v.x<<","<<v.y<<","<<v.z<<" camera ";for(unsigned row=0;row<3;++row)std::cout<<mv.translation[row]+unit*(double(mv.rotation[row*3])*v.x+double(mv.rotation[row*3+1])*v.y+double(mv.rotation[row*3+2])*v.z)/4096<<",";std::cout<<"\n";}}
                    }
                }
            }
        }
        {PrimitiveRenderer gpu;course.upload_textures(gpu);const std::uint32_t clip0=0xe3000000u|140|(180<<10),clip1=0xe4000000u|180|(220<<10);gpu.submit({&clip0,1});gpu.submit({&clip1,1});
            CourseView view;view.position=course.grid_origin;view.position[1]+=0x40000;view.rotation=matrix_transpose(rotation_yxz(course.grid_angle,0,0));
            for(unsigned block=0;block<course.blocks.size();++block){auto& b=course.blocks[block];auto mesh=decode_road_mesh(course,b.meshes[0]);ModelView mv;mv.rotation=view.rotation;mv.focal=view.focal;LongVector delta;
                for(unsigned j=0;j<3;++j)delta[j]=std::int32_t((std::int64_t(std::int32_t(read(course.geometry,b.header+48+j*4,4)&0xfff00000u))-view.position[j])/256);mv.translation=rotate_long(view.rotation,delta);
                auto primitives=mesh.primitives;mesh.primitives.resize(1);
                for(unsigned p=0;p<primitives.size();++p){mesh.primitives[0]=primitives[p];const std::uint32_t clear[]={0x60000000,140|(180<<16),41|(41<<16)};gpu.submit(clear);draw_model_body(gpu,mesh,mv);unsigned blue=0;
                    for(int y=180;y<=220;++y)for(int x=140;x<=180;++x){auto rgb=gpu.pixel(x,y);if(((rgb>>10)&31)>8 && (rgb&31)<3 && ((rgb>>5)&31)<3)++blue;}
                    if(blue){std::cout<<"BLUE block "<<block<<" primitive "<<p<<" pixels "<<blue<<" group "<<primitives[p].group<<" bias "<<primitives[p].ordering_bias<<" words ";for(auto w:primitives[p].words)std::cout<<std::hex<<w<<' ';std::cout<<std::dec<<'\n';
                        for(auto index:primitives[p].vertices){auto v=mesh.vertices[index];auto transformed=rotate_long(mv.rotation,{v.x,v.y,v.z});std::cout<<"vertex "<<index<<" local "<<v.x<<","<<v.y<<","<<v.z<<" camera "<<transformed[0]+mv.translation[0]<<","<<transformed[1]+mv.translation[1]<<","<<transformed[2]+mv.translation[2]<<'\n';}}
                }
            }
        }
        { // Per-pixel ordering trace using the current normalized road caller.
            PrimitiveRenderer gpu;course.upload_textures(gpu);
            const std::uint32_t area[]={0xe3000000u|160|(200<<10),0xe4000000u|160|(200<<10)};gpu.submit(area);
            CourseView camera;camera.position=course.grid_origin;camera.position[1]+=0x40000;
            camera.rotation=matrix_transpose(rotation_yxz(course.grid_angle,0,0));
            auto visible=select_course_visibility(course,camera);
            for(unsigned block:visible.geometry_blocks){auto mesh=decode_road_mesh(course,course.blocks[block].meshes[0]);
                auto view=course_block_model_view(course,block,camera);view.ordering_bucket_size=32;view.ordering_bias=512;view.course_fog=&course.fog;
                view.road_subdivision=true;view.road_clipped=std::find(visible.clipped_blocks.begin(),visible.clipped_blocks.end(),block)!=visible.clipped_blocks.end();
                if(view.road_clipped){view.clip_planes=course_clip_planes(camera);view.clipped_texture_subdivision=ClippedTextureSubdivision::Road;}
                auto faces=mesh.primitives;mesh.primitives.resize(1);
                for(unsigned i=0;i<faces.size();++i){mesh.primitives[0]=faces[i];
                    const std::uint32_t clear[]={0x60000000,160|(200<<16),1|(1<<16)};gpu.submit(clear);
                    auto stats=draw_model_body(gpu,mesh,view);auto pixel=gpu.pixel(160,200);if(!pixel)continue;
                    int zmax=0;for(unsigned v=0;v<faces[i].vertex_count;++v){auto p=mesh.vertices[faces[i].vertices[v]];
                        auto z=view.translation[2]+((std::int64_t(view.rotation[6])*p.x+std::int64_t(view.rotation[7])*p.y+std::int64_t(view.rotation[8])*p.z)>>12);zmax=std::max(zmax,int(z));}
                    std::cout<<"TRACE road block "<<block<<" face "<<i<<" color "<<std::hex<<pixel<<" flags "<<faces[i].words[0]<<std::dec
                        <<" zmax "<<zmax<<" depth "<<model_ordering_depth(zmax*view.ordering_depth_scale,view,faces[i].ordering_bias)
                        <<" triangles "<<stats.triangles<<" page "<<faces[i].texture_page<<" clut "<<faces[i].texture_clut<<'\n';
                }
            }
        }
    }
    // Independent original-C decode, before any TIM parsing or upload. A
    // shared renderer cannot reveal corruption introduced during extraction.
    auto archive_bytes=read_file(std::filesystem::path(argv[1])/"COURSE.DAT");
    Archive course_archive(archive_bytes);std::size_t decoded_bytes=0;
    check((read(archive_bytes,12,2)&0x8000)!=0,"Course archive is not the expected compressed fixture");
    for(unsigned i=0;i<course_archive.entries().size();++i){
        auto native=course_archive.extract(i);const auto& entry=course_archive.entries()[i];
        Bytes packed(archive_bytes.begin()+entry.offset,archive_bytes.begin()+entry.offset+entry.stored_size);
        packed.resize(packed.size()+4,0);Bytes reference(entry.size+4,0xa5);
        check(reference_course_lz77_decompress(reference.data(),packed.data(),int(entry.size))==reference.data(),"Original LZ return pointer changed");
        check(std::equal(native.begin(),native.end(),reference.begin()),"Course extraction differs from original LZ routine");
        check(std::all_of(reference.begin()+entry.size,reference.end(),[](auto b){return b==0xa5;}),"Original LZ wrote past requested course entry");
        decoded_bytes+=entry.size;
    }
    std::cout<<"Original LZ byte comparison: "<<course_archive.entries().size()<<" course entries, "<<decoded_bytes<<" bytes\n";
    RaceCarTexture binding;unsigned checked_blocks=0,checked_materials=0,checked_surfaces=0;
    for(unsigned i=0;i<system.course_codes.size();++i){RaceCourseAssets course(argv[1],i);
        // Original in-place fixup routines independently locate each road
        // mesh, wall/grid/visibility tail and the following material table.
        static_assert(sizeof(void*)==4,"Original pointer fixups require Win32");
        auto fixed=course.geometry;auto* base=reinterpret_cast<char*>(fixed.data());
        auto offset=[&](const void* pointer){auto* p=static_cast<const char*>(pointer);
            check(p>=base && p<=base+fixed.size(),"Original course pointer outside geometry");return std::size_t(p-base);};
        auto pointer_at=[&](std::size_t at){return reinterpret_cast<void*>(std::uintptr_t(read(fixed,at,4)));};
        auto* header=static_cast<char*>(course_fixup_header_lists(base));auto header_offset=offset(header);
        check(read(fixed,header_offset+4,2)==course.blocks.size(),"Original road block count differs");
        check(read(fixed,header_offset+6,2)==course.road_material_count,"Original road material count differs");
        auto* cursor=header+12+course.blocks.size()*4;
        for(const auto& block:course.blocks){
            check(offset(cursor)==block.header,"Original road block start differs");auto* node=cursor;cursor+=164;
            for(const auto& mesh:block.meshes){auto at=offset(cursor);check(at==mesh.header,"Original road mesh header differs");
                cursor=course_fixup_block_mesh(cursor);
                check(offset(pointer_at(at))==mesh.vertices,"Original road vertex pointer differs");
                for(unsigned group=0;group<8;++group)
                    check(offset(pointer_at(at+4+group*4))==mesh.primitives[group],"Original road primitive pointer differs");
                check(offset(pointer_at(at+36))==mesh.billboards && offset(pointer_at(at+40))==mesh.flares && offset(cursor)==mesh.end,"Original road mesh tail differs");
            }
            cursor=static_cast<char*>(course_skip_wall_edges(reinterpret_cast<int*>(cursor)));
            auto grid=offset(cursor);check(grid==block.surface_grid,"Original surface-grid offset differs");
            cursor=reinterpret_cast<char*>(course_fixup_surface_grid(cursor,node));
            for(unsigned cell=0;cell<16;++cell){auto entries=offset(pointer_at(grid+40+cell*4));
                for(unsigned j=0;j<block.surfaces[cell].size();++j){
                    check(offset(pointer_at(entries+j*4))==block.surfaces[cell][j],"Original collision-to-road primitive binding differs");++checked_surfaces;
                }
            }
            cursor=static_cast<char*>(course_skip_vis_list(reinterpret_cast<unsigned short*>(cursor)));++checked_blocks;
        }
        check(offset(cursor)==course.road_materials,"Original material table starts at a different offset");
        for(unsigned j=0;j<course.road_material_count*32;++j)
            check(static_cast<unsigned char>(cursor[j])==course.geometry[course.road_materials+j],"Original fixup changed material UV/page/CLUT/threshold");
        checked_materials+=course.road_material_count;
        // Execute the unmodified original TIM upload routines, including
        // their palette-depth branches, image rectangles and upload order.
        PrimitiveRenderer native,reference;course.upload_textures(native);original_texture_target=&reference;
        for(const auto& texture:course.texture_entries){
            alignas(4) std::array<unsigned char,24> slot{};
            auto* header=reinterpret_cast<int*>(course.textures.data()+texture.offset);
            auto* next=tim_upload_clut(slot.data(),reinterpret_cast<char*>(header)+8,header);
            tim_upload_pixels(slot.data(),next,header);
        }
        original_texture_target=nullptr;
        for(int y=0;y<512;++y)for(int x=0;x<1024;++x)
            check(native.pixel(x,y)==reference.pixel(x,y),"Course texture memory differs from original C uploads");
        for(auto& texture:course.texture_entries){auto p=texture.offset+8;unsigned blocks=(read(course.textures,texture.offset+4,4)&8)?2:1;
            for(unsigned k=0;k<blocks;++k){auto size=read(course.textures,p,4),x=read(course.textures,p+4,2),y=read(course.textures,p+6,2),w=read(course.textures,p+8,2),h=read(course.textures,p+10,2);
                for(unsigned page:{7u,8u,9u,23u,24u,25u})
                    check(!overlap(x,y,w,h,(page&15)*64,(page>>4)*256,64,256),"Course texture overlaps a race car texture slot");
                for(unsigned clut:{0x4014u,0x5014u,0x6014u,0x7014u,0x4018u,0x5018u})
                    check(!overlap(x,y,w,h,(clut&63)*16,clut>>6,64,12),"Course texture overlaps a race car lighting palette slot");
                if(overlap(x,y,w,h,320,256,64,256))++old_overlap;p+=size;
            }
        }
    }
    std::cout<<"Original course fixups: "<<checked_blocks<<" blocks, "<<checked_surfaces<<" collision surface bindings, "<<checked_materials<<" unchanged material rows\n";
    ArcadeCars cars(argv[1]);unsigned colors=0;
    for(unsigned pair=0;pair<cars.pair_count();++pair){auto asset=cars.load_pair(pair);
        for(unsigned color=0;color<asset.texture.palettes.size();++color){PrimitiveRenderer renderer;
            std::vector<std::uint16_t> sentinel(1024*512,0x1234);renderer.upload(0,0,1024,512,sentinel);
            asset.texture.upload_color(renderer,binding.page,binding.clut,color);
            for(unsigned y=0;y<256;++y)for(unsigned x=0;x<64;++x)check(renderer.pixel(448+x,y)==asset.texture.texels[y*64+x],"Race image differs");
            for(unsigned y=0;y<4;++y)for(unsigned x=0;x<64;++x)check(renderer.pixel(320+x,256+y)==asset.texture.palettes[color][y*64+x],"Selected paint palette differs");
            check(renderer.pixel(320,260)==0x1234 && renderer.pixel(384,256)==0x1234,"Unselected palette or menu destination overwritten");++colors;
        }
    }
    std::cout<<"PASS: "<<colors<<" paint palettes uploaded individually; original race slots do not overlap any of "<<system.course_codes.size()<<" courses. Old page overlaps "<<old_overlap<<" course blocks.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
