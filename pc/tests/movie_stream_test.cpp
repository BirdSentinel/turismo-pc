#include "movie_stream.hpp"
#include "mdec.hpp"
#include <iostream>
#include <algorithm>
#include <bit>
#include <cstring>
#include <SDL3/SDL.h>
#include <stdexcept>
using namespace turismo;
extern "C" {
unsigned int k_gtos_mdec_vlc_biased_base[768];
void mdec_vlc_decode(unsigned short*,unsigned short*);
int native_vlc_clz(unsigned int value){return std::countl_zero(value);}
}
namespace {const std::uint8_t* input_end;}
extern "C" void* lz77_decompress(void* dst,void* src,int size){
    auto* begin=static_cast<std::uint8_t*>(src);auto decoded=decompress_lz({begin,std::size_t(input_end-begin)},size);
    std::memcpy(dst,decoded.data(),decoded.size());return dst;
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==4,"Need data, generated assets and output directory");SystemData system(argv[1]);
    check(system.movie_clips.size()==11,"US movie table count");
    auto table=read_file(std::filesystem::path(argv[2])/"gtos_mdec_vlc.bin");
    check(table.size()==sizeof(k_gtos_mdec_vlc_biased_base),"Movie VLC table size");
    std::memcpy(k_gtos_mdec_vlc_biased_base,table.data(),table.size());
    auto decode=[&](const Bytes& payload){
        auto native=decode_gt_vlc(payload,table);auto padded=payload;padded.resize(payload.size()+16);
        input_end=padded.data()+payload.size();std::vector<unsigned short> reference(native.codes.size()+66,0xffff);
        mdec_vlc_decode(reinterpret_cast<unsigned short*>(padded.data()),reference.data());
        check(std::equal(native.codes.begin(),native.codes.end(),reference.begin()+2),"Movie VLC differs from original game C");
        return decode_run_levels(native);
    };
    unsigned total=0;
    for(unsigned clip=0;clip<system.movie_clips.size();++clip){
        MovieClipReader reader(std::filesystem::path(argv[1])/"STREAM.DAT",system.movie_clips[clip]);
        unsigned frames=0,previous=0,previous_sector=0;std::optional<MovieFrame> last;
        while(auto frame=reader.next()){
            check(frame->number>previous,"Movie frame numbers not increasing");previous=frame->number;
            check(frame->ready_sector>previous_sector && frame->ready_sector<=system.movie_clips[clip].sectors,"Movie sector delivery position");previous_sector=frame->ready_sector;
            if(frames==0){auto image=decode(frame->payload);check(!image.pixels.empty(),"Empty first movie frame");
                std::cout<<"Clip "<<clip<<" first image "<<image.width<<"x"<<image.height<<" ";}
            if(clip==10 && (frame->number==1000 || frame->number==2600)){
                auto image=decode(frame->payload);std::filesystem::create_directories(argv[3]);
                auto* surface=SDL_CreateSurfaceFrom(image.width,image.height,SDL_PIXELFORMAT_ARGB8888,image.pixels.data(),image.width*4);
                auto path=std::filesystem::path(argv[3])/("opening-"+std::to_string(frame->number)+".bmp");
                check(surface && SDL_SaveBMP(surface,path.string().c_str()),"Cannot save decoded opening frame");SDL_DestroySurface(surface);
            }
            last=std::move(frame);++frames;
        }
        check(last && last->last,"Movie did not reach source final-frame marker");
        check(!decode(last->payload).pixels.empty(),"Empty final movie frame");
        check(!reader.next(),"Movie reader restarted after end");
        std::cout<<frames<<" frames, last "<<last->number<<"\n";total+=frames;
    }
    // The raw stream has 18464 starts: each clip repeats its last frame five
    // extra times. Original movie_ring_push_sector ends on its first copy.
    check(total==18409,"Movie sector inventory differs from supplied stream");
    auto packet=[](unsigned number,unsigned chunk,unsigned chunks,unsigned last){
        Bytes bytes(2048,0);auto put=[&](unsigned at,unsigned value,unsigned count){for(unsigned n=0;n<count;++n)bytes[at+n]=value>>(n*8);};
        put(0,0x53490160,4);put(4,chunk,2);put(6,chunks,2);put(8,number,4);put(16,last|0x80000000u,4);
        std::fill(bytes.begin()+32,bytes.end(),std::uint8_t(number*8+chunk));return bytes;
    };
    auto fixture=std::filesystem::path(argv[3])/"sector-fixture.dat";
    auto write=[&](std::initializer_list<Bytes> sectors){std::ofstream out(fixture,std::ios::binary|std::ios::trunc);
        for(const auto& sector:sectors)out.write(reinterpret_cast<const char*>(sector.data()),sector.size());
        check(bool(out),"Cannot write movie sector fixture");};
    write({packet(1,0,2,3),Bytes(2048),packet(2,0,2,3),packet(2,1,2,3),packet(3,0,1,3)});
    {MovieClipReader reader(fixture,{0,5});auto first=reader.next(),second=reader.next();
        check(first && first->number==2 && first->payload.size()==4032 && first->payload[0]==16 && first->payload[2016]==17,"Movie recovery mixed incomplete predecessor with new frame");
        check(second && first->ready_sector==4 && second->ready_sector==5,"Movie timing omitted dropped or non-video sectors");
        check(second && second->number==3 && second->last && !reader.next(),"Movie final marker or non-video sector handling");}
    write({packet(1,0,3,2),packet(1,2,3,2),packet(2,0,1,2)});
    {MovieClipReader reader(fixture,{0,3});auto frame=reader.next();check(frame && frame->number==2 && frame->last,"Out-of-order frame was not skipped");}
    auto rejects=[&](auto operation){bool rejected=false;try{operation();}catch(const std::runtime_error&){rejected=true;}check(rejected,"Malformed movie accepted");};
    rejects([&]{MovieClipReader reader(fixture,{2,2});});
    write({packet(1,0,0,1)});rejects([&]{MovieClipReader reader(fixture,{0,1});reader.next();});
    write({packet(1,0,2,1)});rejects([&]{MovieClipReader reader(fixture,{0,1});reader.next();});
    write({Bytes(2047)});rejects([&]{MovieClipReader reader(fixture,{0,1});});
    std::cout<<"PASS: all 11 clip ranges, "<<total<<" complete video frames; first/last image decode per clip\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
