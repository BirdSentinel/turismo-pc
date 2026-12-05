// Renders course-only views (sky + road + scene objects) along each course at
// the PC native-resolution layout, once with the original PS1 draw distance
// and once with the draw-distance extension, and saves them stacked
// (<course>-<sector>.bmp: top = original, bottom = extended). Prints how many
// course blocks each variant draws, and checks the extension never draws
// fewer blocks than the original.
//   turismo-draw-distance-capture DATA OUTDIR [factor=4] [course...]
#include "course_renderer.hpp"
#include "sky.hpp"
#include "system_data.hpp"
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const std::string& why){if(!good)throw std::runtime_error(why);}
static void save_bmp(const std::filesystem::path& path,const Image& image){
    std::ofstream file(path,std::ios::binary);
    const std::uint32_t row=std::uint32_t(image.width)*3+3&~3u,size=54+row*std::uint32_t(image.height);
    auto u32=[&](std::uint32_t v){file.put(char(v));file.put(char(v>>8));file.put(char(v>>16));file.put(char(v>>24));};
    auto u16=[&](std::uint16_t v){file.put(char(v));file.put(char(v>>8));};
    file.put('B');file.put('M');u32(size);u32(0);u32(54);u32(40);u32(std::uint32_t(image.width));u32(std::uint32_t(image.height));
    u16(1);u16(24);u32(0);u32(row*std::uint32_t(image.height));u32(2835);u32(2835);u32(0);u32(0);
    for(int y=image.height-1;y>=0;--y){
        for(int x=0;x<image.width;++x){auto p=image.pixels[std::size_t(y)*image.width+x];file.put(char(p));file.put(char(p>>8));file.put(char(p>>16));}
        for(auto pad=row-std::uint32_t(image.width)*3;pad;--pad)file.put(0);
    }
}
static std::uint32_t word(const Bytes& data,std::size_t at){std::uint32_t v=0;for(unsigned b=0;b<4;++b)v|=std::uint32_t(data.at(at+b))<<(b*8);return v;}
int main(int argc,char** argv){try{
    check(argc>=3,"Usage: turismo-draw-distance-capture DATA OUTDIR [factor] [course...]");
    const int factor=argc>3?std::atoi(argv[3]):4;check(factor>1 && factor<=8,"factor must be 2..8");
    std::filesystem::path out=argv[2];std::filesystem::create_directories(out);
    SystemData system(argv[1]);
    std::vector<unsigned> courses;
    for(int i=4;i<argc;++i)courses.push_back(unsigned(std::atoi(argv[i])));
    if(courses.empty())for(unsigned i=0;i<system.course_codes.size();++i)courses.push_back(i);
    constexpr int logical_w=426,logical_h=240,width=1278,height=720,extension=53;
    for(auto id:courses){
        RaceCourseAssets course(argv[1],id);SkyAssets sky(argv[1],system.course_skies.at(id));
        PrimitiveRenderer renderer;sky.upload(renderer);course.upload_textures(renderer);
        auto center=[&](unsigned block){LongVector c{};for(unsigned a=0;a<3;++a)c[a]=std::int32_t(word(course.geometry,course.blocks[block].header+48+a*4));return c;};
        std::size_t original_total=0,extended_total=0,primitives[2]{};double append_ms[2]{},draw_ms[2]{};
        const unsigned step=std::max<unsigned>(1,unsigned(course.blocks.size())/6);
        for(unsigned sector=0;sector<course.blocks.size();sector+=step){
            // Look from this block's centre toward the block three links ahead.
            unsigned ahead=sector;for(int k=0;k<3;++k)ahead=course.blocks[ahead].next<course.blocks.size()?course.blocks[ahead].next:ahead;
            if(ahead==sector)continue;
            auto from=center(sector),to=center(ahead);
            from[1]+=0x20000; // eye height above the block centre (world Y is up)
            double dir[3];for(unsigned a=0;a<3;++a)dir[a]=double(to[a])-from[a];
            dir[1]=0; // level camera: course heights only tilt it
            int best_yaw=0;double best=-1e300;
            for(int yaw=0;yaw<4096;yaw+=4){
                auto f=rotate_long(rotation_yxz(yaw,0,0),{0,0,0x10000});
                double dot=f[0]*dir[0]+f[2]*dir[2];if(dot>best){best=dot;best_yaw=yaw;}
            }
            CourseView view;view.rotation=matrix_transpose(rotation_yxz(best_yaw,0,0));view.position=from;
            view.sector=sector;view.center_x=160+extension;view.viewport_width=logical_w;view.lod_width=320;
            Image stacked{width,height*2,std::vector<std::uint32_t>(std::size_t(width)*height*2)};
            std::size_t counts[2]{};
            for(int pass=0;pass<2;++pass){
                auto shown=view;if(pass)apply_race_draw_distance(shown,factor);
                renderer.set_output_target(width,height,logical_w,logical_h);
                const std::uint32_t area[]={0xe3000000u,0xe4000000u|unsigned(logical_w-1)|(unsigned(logical_h-1)<<10)};renderer.submit(area);
                ModelView sky_view;sky_view.rotation=shown.rotation;sky_view.focal=shown.focal;sky_view.center_x=shown.center_x;sky_view.center_y=shown.center_y;
                sky_view.clip_planes=course_clip_planes(shown);draw_sky(renderer,sky,sky_view,logical_w,logical_h);
                ModelDrawQueue queue;
                auto t0=std::chrono::steady_clock::now();
                auto stats=append_road(queue,course,shown);
                auto t1=std::chrono::steady_clock::now();
                queue.draw(renderer);
                auto t2=std::chrono::steady_clock::now();
                append_ms[pass]+=std::chrono::duration<double,std::milli>(t1-t0).count();
                draw_ms[pass]+=std::chrono::duration<double,std::milli>(t2-t1).count();
                primitives[pass]+=stats.primitives;
                counts[pass]=select_course_visibility(course,shown).geometry_blocks.size();
                auto image=renderer.read_target();
                for(int y=0;y<height;++y)std::copy_n(image.pixels.begin()+std::size_t(y)*image.width,width,stacked.pixels.begin()+std::size_t(y+pass*height)*width);
            }
            original_total+=counts[0];extended_total+=counts[1];
            check(counts[1]>=counts[0],"course "+std::to_string(id)+" sector "+std::to_string(sector)+": extension draws fewer blocks");
            save_bmp(out/("course"+std::to_string(id)+"-"+std::to_string(sector)+".bmp"),stacked);
        }
        std::cout<<"course "<<id<<": "<<course.blocks.size()<<" blocks, drawn original "<<original_total<<" / extended "<<extended_total
                 <<"; primitives "<<primitives[0]<<" / "<<primitives[1]<<"; append ms "<<append_ms[0]<<" / "<<append_ms[1]
                 <<"; draw ms "<<draw_ms[0]<<" / "<<draw_ms[1]<<'\n';
    }
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
