#include "gpu.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
namespace {
unsigned xy(int x,int y){return (unsigned(x)&65535)|(unsigned(y)<<16);}
unsigned offset(int x,int y){return 0xe5000000u|(unsigned(x)&2047)|((unsigned(y)&2047)<<11);}
}
int main(){try{
 unsigned cases=0;
 // SCPH-5501 gpuraster_safe/02QDL: x=-208 plus offset=-1024
 // draws all 512 pixels in the x=816..847, y=300..315 box.
 // https://psx.wiki/tests/gpu-rasterization/
 // Extend the same origin rule over every rectangle opcode and Y overflow.
 for(unsigned op=0x60;op<=0x7f;++op)for(bool wrap_y:{false,true}){
  PrimitiveRenderer gpu;std::vector<std::uint16_t> texture(64,0xffff);gpu.upload(640,256,8,8,texture);
  std::uint32_t env[]={0xe100013au,0xe20003ffu,offset(-1024,wrap_y?-1024:0)};gpu.submit(env);
  std::vector<std::uint32_t> p={op<<24|0x808080u,xy(-208,wrap_y?-724:300)};
  if(op&4)p.push_back(0);if(((op>>3)&3)==0)p.push_back(xy(32,16));gpu.submit(p);
  unsigned size=(op>>3)&3,w=size==0?32:size==1?1:size==2?8:16,h=size==0?16:w;
  unsigned count=0;
  for(int y=299;y<=316;++y)for(int x=815;x<=848;++x){bool inside=x>=816&&x<816+int(w)&&y>=300&&y<300+int(h);
   auto expected=inside?((op&4)?0xffff:0x4210):0;
   if(gpu.pixel(x,y)!=expected)throw std::runtime_error("Rectangle origin wrap/opcode mismatch");
   count+=gpu.pixel(x,y)!=0;
  }
  if(count!=w*h)throw std::runtime_error("Rectangle wrap coverage count");++cases;
 }
 // Wrapping a positive sum produces a negative origin; clipping must retain
 // the original source position, not restart UVs at the viewport boundary.
 {PrimitiveRenderer gpu;std::vector<std::uint16_t> texture(64);
  for(unsigned i=0;i<64;++i)texture[i]=0x8000|i;gpu.upload(640,256,64,1,texture);
  std::uint32_t env[]={0xe100011au,offset(1000,0)};gpu.submit(env);
  std::uint32_t p[]={0x65808080u,xy(1000,20),0,xy(64,1)};gpu.submit(p);
  for(int x=0;x<17;++x)if(gpu.pixel(x,20)!=(x<16?0x8000|unsigned(x+48):0))throw std::runtime_error("Wrapped negative origin lost clipped UV phase");
 }
 // Hardware tile 1016..1031: eight visible pixels on the right, no wrap to 0.
 {PrimitiveRenderer gpu;std::uint32_t p[]={0x600000ffu,xy(1016,20),xy(16,1)};gpu.submit(p);
  for(int x=0;x<1024;++x)if(gpu.pixel(x,20)!=(x>=1016?31:0))throw std::runtime_error("Rectangle extent wrapped into the left edge");
 }
 // Reconstruct the measured 32x16 triangle/line and the 120x16 triangle
 // crossing +1023. Counts are the published 272, 32, and 247 respectively.
 for(unsigned kind=0;kind<3;++kind){PrimitiveRenderer gpu;
  std::uint32_t env=offset(kind==2?512:-1024,0);gpu.submit({&env,1});
  if(kind==1){std::uint32_t p[]={0x400000ffu,xy(-208,300),xy(-177,315)};gpu.submit(p);}
  else{int x=kind==2?400:-208,w=kind==2?120:32;std::uint32_t p[]={0x200000ffu,xy(x,300),xy(x+w,300),xy(x,316)};gpu.submit(p);}
  unsigned count=0;int left=kind==2?912:816,width=kind==2?16:32;
  for(int y=300;y<316;++y)for(int x=left;x<left+width;++x)count+=gpu.pixel(x,y)!=0;
  if(count!=(kind==0?272:kind==1?32:247))throw std::runtime_error("Hardware polygon/line offset wrap count");
 }
 // Attribute phase is invariant under the common 2048-pixel translation,
 // including Gouraud/textured triangles and quad halves. Compare full VRAM
 // destinations with an equivalent explicit positive-coordinate packet.
 for(unsigned op=0x20;op<=0x3f;++op){PrimitiveRenderer wrapped,explicit_position;
  std::vector<std::uint16_t> texture(64*64);for(unsigned i=0;i<texture.size();++i)texture[i]=0x8000|(i&32767);
  wrapped.upload(640,0,64,64,texture);explicit_position.upload(640,0,64,64,texture);
  std::uint32_t env[]={0xe100022au,offset(-1024,-1024)};wrapped.submit(env);
  env[1]=offset(0,0);explicit_position.submit(env);
  unsigned n=(op&8)?4:3;std::vector<std::uint32_t> a,b;
  for(unsigned i=0;i<n;++i){
   if(i==0||(op&16)){unsigned color=(i==0?op<<24:0)|(0x4080c0u+i*0x102010u);a.push_back(color);b.push_back(color);}
   int x=816+int(i&1)*32,y=300+int(i>>1)*16;
   a.push_back(xy(x-1024,y-1024));b.push_back(xy(x,y));
   if(op&4){unsigned uv=(i&1)*47+((i>>1)*39<<8)|(i==1?0x010a0000u:0);a.push_back(uv);b.push_back(uv);}
  }
  wrapped.submit(a);explicit_position.submit(b);
  if(wrapped.read_display(800,288,64,48).pixels!=explicit_position.read_display(800,288,64,48).pixels)throw std::runtime_error("Wrapped polygon attribute phase changed");
 }
 std::cout<<"PASS: "<<cases<<" rectangle opcode/axis wrap cases; clipped UV phase, extents, three hardware polygon/line counts and 32 polygon attribute comparisons\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
