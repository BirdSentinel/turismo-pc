#include "sky.hpp"
#include "model_bounds.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
namespace {
// This original routine has no PS1 instructions or hardware dependencies.
extern "C" {
#define clip_box_plane_2d native_sky_clip_box_plane_2d
#include "../src/GTMAIN/clip_box_plane_2d.c"
#undef clip_box_plane_2d
}
static_assert(sizeof(ClipBox)==76 && offsetof(ClipBox,quad)==36);
struct Reader {
    std::span<const std::uint8_t> bytes;
    void need(std::size_t p,std::size_t n) const{if(p>bytes.size()||n>bytes.size()-p)throw std::runtime_error("Truncated sky asset");}
    unsigned half(std::size_t p) const{need(p,2);return bytes[p]|(unsigned(bytes[p+1])<<8);}
    unsigned word(std::size_t p) const{return half(p)|(half(p+2)<<16);}
    std::string name(std::size_t p) const{need(p,16);auto first=bytes.begin()+p,last=first+16;return std::string(first,std::find(first,last,0));}
};
}
SkyAssets::SkyAssets(const std::filesystem::path& data,unsigned index) {
    Archive archive(read_file(data/"BG.DAT"));
    if(index>=archive.entries().size()/2)throw std::out_of_range("Sky archive index");
    textures_=archive.extract(index*2);auto geometry=archive.extract(index*2+1);
    Reader tex{textures_},geo{geometry};
    struct Texture {std::string name;unsigned clut{},page{},u{},v{};};std::vector<Texture> textures;
    auto count=tex.word(0);if(count>(textures_.size()-4)/20)throw std::runtime_error("Sky texture count");
    for(unsigned i=0;i<count;++i) {
        auto p=4+i*20,offset=tex.word(p+16);tex.need(offset,8);
        decode_tim(tex.bytes.subspan(offset));tim_offsets_.push_back(offset);
        Texture texture;texture.name=tex.name(p);auto flags=tex.word(offset+4),pixel=offset+8;
        if(flags&8){texture.clut=(tex.half(pixel+4)>>4)|(tex.half(pixel+6)<<6);pixel+=tex.word(pixel);}
        unsigned depth=flags&7,x=tex.half(pixel+4),y=tex.half(pixel+6);
        if(depth>2)throw std::runtime_error("Sky texture depth");
        texture.page=(x>>6)|((y>>8)<<4)|(depth<<7);texture.u=(x&63)<<(2-depth);texture.v=y&255;
        textures.push_back(texture);
    }
    geo.need(0,56);if(!std::equal(geometry.begin(),geometry.begin()+10,"@(#)GT-SKY"))throw std::runtime_error("Sky model signature");
    fill_colors={geo.word(16),geo.word(20)};
    unsigned vertices=geo.word(36);if(vertices>(geometry.size()-56)/8)throw std::runtime_error("Sky vertex count");
    std::size_t start=56+vertices*8,size=0;std::array<unsigned,8> counts{};
    constexpr unsigned strides[8]={28,32,36,44,40,48,48,60};
    for(unsigned i=0;i<8;++i){counts[i]=geo.half(40+i*2);size+=counts[i]*strides[i];}
    geo.need(start,size*2);auto names=start+size*2;auto names_count=geo.word(names);names+=4;
    if(names_count>(geometry.size()-names)/16)throw std::runtime_error("Sky material count");
    std::vector<unsigned> material;
    for(unsigned i=0;i<names_count;++i) {
        auto name=geo.name(names+i*16);auto it=std::find_if(textures.begin(),textures.end(),[&](auto& t){return t.name==name;});
        if(it==textures.end())throw std::runtime_error("Missing sky texture: "+name);
        material.push_back(static_cast<unsigned>(it-textures.begin()));
    }
    for(unsigned list=0;list<2;++list) {
        auto& model=models[list];
        for(unsigned i=0;i<vertices;++i){auto p=56+i*8;model.vertices.push_back({static_cast<std::int16_t>(geo.half(p)),static_cast<std::int16_t>(geo.half(p+2)),static_cast<std::int16_t>(geo.half(p+4)),0});}
        auto p=start+list*size;
        for(unsigned group=0;group<8;++group)for(unsigned i=0;i<counts[group];++i,p+=strides[group]) {
            ModelPrimitive primitive;bool quad=group&1,shaded=group&2,textured=group&4;
            primitive.group=group;primitive.vertex_count=quad?4:3;
            unsigned a=geo.word(p),b=geo.word(p+4);
            // sky_draw_mesh selects one of two OT entries from flag bit 24;
            // unlike cars, sky polygons are never sorted by camera depth.
            primitive.ordering_bias=(a&0x01000000u)?0:1;
            primitive.vertices={a&4095,(a>>12)&4095,b&4095,(b>>12)&4095};
            if(quad)std::swap(primitive.vertices[2],primitive.vertices[3]);
            for(unsigned k=0;k<primitive.vertex_count;++k)if(primitive.vertices[k]>=vertices)throw std::runtime_error("Sky vertex index");
            primitive.words[3]=geo.word(p+12);
            unsigned step=textured?12:8,extra=textured?7:4;
            if(shaded){primitive.words[extra]=geo.word(p+12+step);primitive.words[extra+1]=geo.word(p+12+step*2);if(quad){primitive.words[extra+2]=primitive.words[extra+1];primitive.words[extra+1]=geo.word(p+12+step*3);}}
            if(textured) {
                unsigned step_uv=shaded?12:8,slot=geo.half(p+22);
                if(slot>=material.size())throw std::runtime_error("Sky material index");
                const auto& t=textures[material[slot]];
                auto uv=[&](unsigned k){auto raw=geo.word(p+20+k*step_uv);return ((raw+t.u)&255)|((((raw>>8)+t.v)&255)<<8);};
                primitive.words[4]=uv(0);primitive.words[5]=uv(1);primitive.words[6]=quad?(uv(2)<<16)|uv(3):uv(2);
                primitive.texture_override=true;primitive.texture_clut=t.clut;
                primitive.texture_page=(geo.word(p+20+step_uv)>>16&0x60)|t.page;
            }
            model.primitives.push_back(primitive);
        }
    }
}
void SkyAssets::upload(PrimitiveRenderer& renderer) const {for(auto offset:tim_offsets_)renderer.upload_tim(std::span(textures_).subspan(offset));}
void draw_sky_backdrop(PrimitiveRenderer& renderer,const SkyAssets& sky,const ModelView& camera,int width,int height) {
    if(width<=0 || width>1024 || height<=0 || height>1024 || camera.focal<=0)throw std::invalid_argument("Sky view");
    // Each race scene starts with GTMAIN's draw environment, including mirrors.
    // SetDefDrawEnv selects page 640,0, dithering and an empty texture window.
    // HUD/material commands from the previous view must not leak into this one.
    const std::uint32_t environment[]={0xe100060au,0xe2000000u};
    renderer.submit(environment);
    ClipBox box{};box.w=static_cast<short>(width);box.h=static_cast<short>(height);
    // camera_update_viewport_bounds normalizes screen bounds before the
    // original splitter rounds each Q12 product to a signed short.
    box.quad.x0=static_cast<short>(-camera.center_x*4096/camera.focal);
    box.quad.x1=static_cast<short>((width-camera.center_x)*4096/camera.focal);
    box.quad.y0=static_cast<short>(camera.center_y*4096/camera.focal);
    box.quad.y1=static_cast<short>((camera.center_y-height)*4096/camera.focal);
    const short vertices[8][2]={{0,0},{static_cast<short>(width),0},{0,static_cast<short>(height)},
        {static_cast<short>(width),static_cast<short>(height)},{0,0},{0,0},
        {static_cast<short>(width),0},{0,static_cast<short>(height)}};
    for(unsigned i=0;i<8;++i)for(unsigned j=0;j<2;++j)box.quad.vert[i][j]=vertices[i][j];
    Plane2D plane{static_cast<short>(camera.rotation[1]),static_cast<short>(camera.rotation[4]),static_cast<short>(camera.rotation[7])};
    unsigned mask=native_sky_clip_box_plane_2d(&box,&plane);
    auto c0=sky.fill_colors[mask<8?0:1],c1=sky.fill_colors[mask<8?1:0];
    std::vector<std::vector<std::uint32_t>> packets;
    auto polygon=[&](unsigned color,std::initializer_list<unsigned> indices){
        std::vector<std::uint32_t> packet{indices.size()==4?(color|0x08000000u):(color&~0x08000000u)};
        for(auto index:indices){auto& v=box.quad.vert[index];packet.push_back(std::uint16_t(v[0])|(unsigned(std::uint16_t(v[1]))<<16));}
        packets.push_back(std::move(packet));
    };
    // Preserve draw_sky_backdrop's topology and OT prepend order.
    switch(mask){
    case 0:case 15:polygon(c1,{0,1,2,3});break;
    case 1:case 14:polygon(c0,{0,4,5});polygon(c1,{5,1,3});polygon(c1,{5,4,3,2});break;
    case 2:case 13:polygon(c0,{5,1,6});polygon(c1,{5,0,2});polygon(c1,{5,6,2,3});break;
    case 3:case 12:polygon(c0,{4,0,6,1});polygon(c1,{4,2,6,3});break;
    case 4:case 11:polygon(c0,{7,2,4});polygon(c1,{7,0,4});polygon(c1,{7,0,3,1});break;
    case 5:case 10:polygon(c0,{5,0,7,2});polygon(c1,{5,1,7,3});break;
    case 7:case 8:polygon(c1,{7,6,3});polygon(c0,{7,6,1});polygon(c0,{7,1,2,0});break;
    default:break;
    }
    for(auto it=packets.rbegin();it!=packets.rend();++it)renderer.submit(*it);
}
ModelDrawStats draw_sky(PrimitiveRenderer& renderer,const SkyAssets& sky,const ModelView& camera,int width,int height,unsigned list) {
    if(list>=2)throw std::invalid_argument("Sky list");
    draw_sky_backdrop(renderer,sky,camera,width,height);
    auto view=camera;view.translation={0,0,0};
    view.sky_projection=true;
    view.near_z=(view.focal>>1)+1;
    view.subdivision_width=width;view.subdivision_height=height;
    if(std::all_of(view.clip_planes.begin(),view.clip_planes.end(),[](auto p){return p==ShortVector{};}))
        view.clip_planes=model_clip_planes(view,0,0);
    view.ordering_bucket_size=1;view.ordering_bucket_limit=0;view.ordering_bias=0;
    return draw_model_body(renderer,sky.models[list],view);
}
}
