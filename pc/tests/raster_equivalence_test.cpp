#include "gpu.hpp"
#include <chrono>
#include <iostream>
#include <stdexcept>
using namespace turismo;
int main(){try{
    // Native regression fingerprints, not hardware correctness oracles.
    // Flat and raw-textured hashes retain their previous baselines. Gouraud
    // hashes were refreshed for Q12 interpolation, separately checked against
    // hardware CRCs by color_interpolation_test. UV hardware samples are in
    // texture_interpolation_test. Keep all 32 opcodes covered.
    constexpr std::uint64_t expected[]={
        0xf75705d55b1ee0e9ull,0x9b32bdf50171eeafull,0xc72860b3186e302aull,0xa5a6a2b294cf6165ull,
        0x306c30cc6a46cac0ull,0x4db5225b51a6cd68ull,0x169c4ac49bdd60edull,0xae6cc6375dc6b5a0ull,
        0x8de99de9e7542246ull,0xdfdb2e2a45c709deull,0x468811a59b6f5c92ull,0xbbc4f7e4e34d4327ull,
        0x5cc74dded39258dull,0xe646ac1c8df30715ull,0x91611d92dfbc5f0aull,0x10e83e9c733c45f0ull,
        0x27012803960df4daull,0x1b46522a62f24f5ull,0xfdff027134379622ull,0xa4fa57f4e4b90a17ull,
        0x70af10b66195622dull,0x188a152da07d5e29ull,0x62367bb65d1159cbull,0x257db0ed76d579adull,
        0xfaf6c77f6c810a78ull,0x46f71bc7f3bb7fa9ull,0x5babbf53c4499351ull,0x8e5a84bda6bc0ef5ull,
        0x598841e6b92af1cull,0xc3f9b4d3d3b704afull,0x551f88bc62f02de0ull,0xf247f4b7d7abab1eull};
    std::uint32_t seed=0x938271ab;auto random=[&](){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;};
    std::vector<std::uint16_t> memory(1024*512);for(auto& p:memory)p=std::uint16_t(random());
    auto start=std::chrono::steady_clock::now();bool baseline_changed=false;
    for(unsigned mode=0;mode<32;++mode){
        PrimitiveRenderer gpu;gpu.upload(0,0,1024,512,memory);
        auto send=[&](std::uint32_t command){gpu.submit({&command,1});};
        send(0xe3000000u|7|(9<<10));send(0xe4000000u|310|(230<<10));
        unsigned page=10|((mode%3)<<7)|((mode%4)<<5);send(0xe1000200u|page);
        send(0xe2000000u|((mode&3)*0x421));send(0xe6000000u|(mode&3));
        send(0xe5000000u|3|(5<<11));
        unsigned op=0x20+mode;bool textured=op&4,gouraud=op&16;unsigned count=(op&8)?4:3;
        for(unsigned n=0;n<128;++n){
            int x=int(random()%360)-30,y=int(random()%280)-30;std::vector<std::uint32_t> packet;
            for(unsigned i=0;i<count;++i){
                if(!i || gouraud)packet.push_back((random()&0xffffff)|(!i?op<<24:0));
                int vx=x+int(random()%97)-48,vy=y+int(random()%97)-48;
                packet.push_back((unsigned(vx)&65535)|(unsigned(vy)<<16));
                if(textured)packet.push_back((random()&65535)|(i==0?0x78000000u:i==1?page<<16:0));
            }
            gpu.submit(packet);
        }
        std::uint64_t hash=14695981039346656037ull;
        for(unsigned y=0;y<240;++y)for(unsigned x=0;x<320;++x){auto p=gpu.pixel(x,y);hash^=p&255;hash*=1099511628211ull;hash^=p>>8;hash*=1099511628211ull;}
        if(hash!=expected[mode]){baseline_changed=true;std::cerr<<"Raster output changed for opcode "<<op<<": 0x"<<std::hex<<hash<<"ull\n"<<std::dec;}
    }
    // Maximum drawable span, shifted into the framebuffer. Check
    // every destination against explicit Q12 planes for this right triangle.
    // Coverage still uses independent 64-bit barycentric edge values.
    for(bool reverse:{false,true}){
        PrimitiveRenderer gpu;
        std::uint32_t offset=0xe5000000u|1|(1<<11);gpu.submit({&offset,1});
        auto xy=[](int x,int y){return (unsigned(x)&65535)|(unsigned(y)<<16);};
        std::array<std::uint32_t,6> packet={0x300000ffu,xy(-1,-1),0xff00u,xy(1022,-1),0xff0000u,xy(-1,510)};
        if(reverse){std::swap(packet[2],packet[4]);std::swap(packet[3],packet[5]);}
        gpu.submit(packet);
        constexpr std::int64_t area=1023ll*511;
        for(int y=0;y<512;++y)for(int x=0;x<1024;++x){
            auto wb=511ll*x,wc=1023ll*y,wa=area-wb-wc;
            auto red=(255*4096-1020*x-2043*y+2048)>>12;
            auto green=(1020*x+2048)>>12,blue=(2043*y+2048)>>12;
            auto expected_pixel=wa>0?std::uint16_t((red>>3)|((green>>3)<<5)|((blue>>3)<<10)):0;
            if(gpu.pixel(x,y)!=expected_pixel)throw std::runtime_error("Maximum-span interpolation differs from Q12 reference");
        }
    }
    // Hardware rejects oversized geometry before clipping, for every polygon
    // opcode. Constant UVs make every textured opcode visibly draw if the
    // rejection is missing. Both axes, winding orders and offsets are covered.
    auto xy=[](int x,int y){return (unsigned(x)&65535)|(unsigned(y)<<16);};
    for(unsigned op=0x20;op<=0x3f;++op)for(bool vertical:{false,true})for(bool reverse:{false,true})for(int shift:{0,17}){
        PrimitiveRenderer gpu;const std::uint16_t white=0xffff;gpu.upload(640,256,1,1,{&white,1});
        std::uint32_t offset=0xe5000000u|unsigned(shift)|(unsigned(shift)<<11);gpu.submit({&offset,1});
        std::array<std::uint32_t,4> positions=vertical?std::array{xy(0,-1),xy(32,-1),xy(0,511),xy(32,511)}:std::array{xy(-1,0),xy(1023,0),xy(-1,32),xy(1023,32)};
        if(reverse){std::swap(positions[0],positions[3]);std::swap(positions[1],positions[2]);}
        std::vector<std::uint32_t> packet;
        for(unsigned n=0;n<((op&8)?4u:3u);++n){
            if(!n || (op&16))packet.push_back(0xffffffu|(!n?op<<24:0));
            packet.push_back(positions[n]);
            if(op&4)packet.push_back(n==1?0x011a0000u:0);
        }
        gpu.submit(packet);
        for(int y=0;y<64;++y)for(int x=0;x<64;++x)if(gpu.pixel(x,y))throw std::runtime_error("Oversized polygon rendered");
    }
    // Reject only the oversized half of a quad; the second triangle survives.
    {PrimitiveRenderer gpu;std::uint32_t quad[]={0x280000ffu,xy(-1024,0),xy(8,8),xy(8,24),xy(24,8)};gpu.submit(quad);
        if(gpu.pixel(12,12)!=31 || gpu.pixel(0,8)!=0)throw std::runtime_error("Quad size rejection must be per triangle");}
    for(bool vertical:{false,true})for(int span:{511,512,1023,1024}){
        PrimitiveRenderer gpu;std::uint32_t line[]={0x400000ffu,xy(-1,-1),vertical?xy(31,span-1):xy(span-1,31)};gpu.submit(line);
        unsigned pixels=0;for(int y=0;y<512;++y)for(int x=0;x<1024;++x)pixels+=gpu.pixel(x,y)!=0;
        if((pixels!=0)!=(span<=(vertical?511:1023)))throw std::runtime_error("Line size boundary");
    }
    if(baseline_changed)return 1;
    std::cout<<"PASS: 4096 polygon packets match baseline; drawable-span interpolation matches explicit Q12 planes; 256 oversized polygons, independent quad halves and line boundaries checked. Raster milliseconds: "<<std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-start).count()<<'\n';
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
