#include "car_assets.hpp"
#include <stdexcept>
extern "C" {extern const unsigned char native_car_slots[40],native_car_first_entries[12],native_car_counts[12];}
namespace turismo {
namespace {
struct Reader {
    std::span<const std::uint8_t> data;
    void need(std::size_t p,std::size_t n) const {
        if(p>data.size() || n>data.size()-p) throw std::runtime_error("Truncated car asset");
    }
    unsigned u16(std::size_t p) const {need(p,2);return data[p]|(unsigned(data[p+1])<<8);}
    std::uint32_t u32(std::size_t p) const {return u16(p)|(u16(p+2)<<16);}
    std::int16_t s16(std::size_t p) const {return static_cast<std::int16_t>(u16(p));}
    ModelVector vector(std::size_t p) const {return {s16(p),s16(p+2),s16(p+4),s16(p+6)};}
};
constexpr unsigned strides[]={16,16,24,28,28,28,36,40};

}
CarModel CarModel::decode(std::span<const std::uint8_t> bytes) {
    Reader r{bytes};r.need(0,64);
    CarModel car;
    for(unsigned i=0;i<4;++i) car.wheel_positions[i]=r.vector(16+i*8);
    car.front_width=r.s16(48);car.front_radius=r.s16(50);
    car.rear_width=r.s16(52);car.rear_radius=r.s16(54);
    unsigned count=r.u16(60);
    if(!count || count>32) throw std::runtime_error("Invalid car LOD count");
    r.need(64,count*8);
    std::size_t p=64+count*8;
    for(unsigned lod=0;lod<count;++lod) {
        r.need(p,80);
        CarModelLod model;
        model.switch_distance=static_cast<std::int32_t>(r.u32(64+lod*8));
        std::int64_t distance=model.switch_distance>>14;
        model.squared_switch_distance=static_cast<std::uint32_t>(distance*distance);
        unsigned vertices=r.u16(p+40),normals=r.u16(p+42);
        // Packed vertex indices are nine bits; reflection-normal indices are ten.
        if(vertices>512 || normals>1024) throw std::runtime_error("Car model index capacity exceeded at LOD "+std::to_string(lod)+": "+std::to_string(vertices)+" vertices, "+std::to_string(normals)+" normals");
        std::array<unsigned,8> groups{};
        for(unsigned i=0;i<8;++i) groups[i]=r.u16(p+44+i*2);
        model.bbox_min=r.vector(p+60);model.bbox_max=r.vector(p+68);model.shift=r.s16(p+76);
        model.camera_size=r.s16(p+78);
        p+=80;r.need(p,(vertices+normals)*8);
        for(unsigned i=0;i<vertices;++i,p+=8) model.vertices.push_back(r.vector(p));
        for(unsigned i=0;i<normals;++i,p+=8) model.normals.push_back(r.vector(p));
        for(unsigned group=0;group<8;++group) {
            r.need(p,groups[group]*strides[group]);
            for(unsigned i=0;i<groups[group];++i,p+=strides[group]) {
                ModelPrimitive primitive;
                primitive.group=group;primitive.word_count=strides[group]/4;primitive.vertex_count=(group&1)?4:3;
                for(unsigned w=0;w<primitive.word_count;++w) primitive.words[w]=r.u32(p+w*4);
                auto indices=primitive.words[0];
                primitive.vertices={indices&511,(indices>>9)&511,(indices>>18)&511,primitive.words[1]&511};
                for(unsigned v=0;v<primitive.vertex_count;++v)
                    if(primitive.vertices[v]>=vertices) throw std::runtime_error("Car primitive vertex outside model");
                model.primitives.push_back(primitive);
            }
        }
        car.lods.push_back(std::move(model));
    }
    r.need(p,32);
    unsigned compact=r.u16(p),wide=r.u16(p+2);
    car.shadow.shift=r.s16(p+4);car.shadow.bbox_min=r.vector(p+8);car.shadow.bbox_max=r.vector(p+16);
    p+=32;
    r.need(p,compact*24+wide*32);
    car.compact_shadow_records.assign(bytes.begin()+p,bytes.begin()+p+compact*24);p+=compact*24;
    car.wide_shadow_records.assign(bytes.begin()+p,bytes.begin()+p+wide*32);
    auto append_shadow=[&](const Bytes& records,unsigned count,unsigned vertices) {
        Reader shadow_reader{records};
        for(unsigned i=0;i<count;++i) {
            unsigned base=static_cast<unsigned>(car.shadow.vertices.size());
            for(unsigned v=0;v<vertices;++v)car.shadow.vertices.push_back(shadow_reader.vector((i*vertices+v)*8));
            ModelPrimitive primitive;primitive.group=vertices==4?1:0;primitive.vertex_count=vertices;
            primitive.vertices={base,base+1,base+2,base+3};
            primitive.words[0]=0x80000000u;primitive.words[1]=0x80000000u;
            primitive.words[3]=vertices==4?0x28000000:0x20000000;
            car.shadow.primitives.push_back(primitive);
        }
    };
    append_shadow(car.compact_shadow_records,compact,3);append_shadow(car.wide_shadow_records,wide,4);
    return car;
}
CarTexture CarTexture::decode(std::span<const std::uint8_t> bytes) {
    Reader r{bytes};r.need(0,0x8060);
    CarTexture texture;unsigned colors=r.u16(14);
    if(!colors || colors>64) throw std::runtime_error("Invalid car color count");
    r.need(0x8060,colors*512);
    for(unsigned i=0;i<16;++i)texture.tint_mask[i]=r.u16(0x20+i*2);
    for(unsigned i=0;i<16384;++i) texture.texels[i]=r.u16(0x60+i*2);
    texture.palettes.resize(colors);
    for(unsigned c=0;c<colors;++c) for(unsigned i=0;i<256;++i)
        texture.palettes[c][i]=r.u16(0x8060+c*512+i*2);
    return texture;
}
void CarTexture::upload(PrimitiveRenderer& renderer,unsigned page,unsigned clut_x,unsigned clut_y) const {
    if(page>31 || clut_x>960 || clut_y+palettes.size()*4>512) throw std::invalid_argument("Car texture destination outside VRAM");
    renderer.upload((page&15)*64,(page>>4)*256,64,256,texels);
    for(unsigned i=0;i<palettes.size();++i) renderer.upload(clut_x,clut_y+i*4,64,4,palettes[i]);
}
void CarTexture::upload_color(PrimitiveRenderer& renderer,unsigned page,unsigned clut,unsigned color) const {
    unsigned x=(clut&63)*16,y=clut>>6;
    if(page>31 || x>960 || y>508 || color>=palettes.size())throw std::invalid_argument("Invalid race car texture binding");
    renderer.upload((page&15)*64,(page>>4)*256,64,256,texels);
    renderer.upload(x,y,64,4,palettes[color]);
}
std::array<std::uint16_t,256> CarTexture::tinted_palette(unsigned color,std::span<const std::uint8_t,4> lighting) const {
    auto palette=palettes.at(color);
    const int alpha=static_cast<std::int16_t>(int(lighting[3])*4096/100);
    const unsigned target=(lighting[0]>>3)|((lighting[1]>>3)<<5)|((lighting[2]>>3)<<10);
    for(unsigned i=0;i<256;++i){unsigned value=palette[i];
        // tint_car_palette preserves transparent black and mask-selected entries.
        if(!(value&0x7fff))continue;
        if(!(tint_mask[i/16]&(1u<<(i%16)))){
            unsigned mixed=alpha<2048?(value&0x8000):0;
            for(unsigned shift:{0u,5u,10u}){
                const auto sum=int((value>>shift)&31)*(4096-alpha)+int((target>>shift)&31)*alpha;
                mixed|=(static_cast<unsigned>(sum)>>12)<<shift;
            }
            value=mixed&65535;
        }
        // Opaque black must not become the transparent texel value.
        palette[i]=static_cast<std::uint16_t>(value?value:0x8000);
    }
    return palette;
}
void CarTexture::upload_race_color(PrimitiveRenderer& renderer,unsigned page,unsigned clut,unsigned color,const std::array<std::uint8_t,12>& lighting) const {
    const unsigned x=(clut&63)*16,y=clut>>6;
    if(page>31 || x>960 || y>500 || color>=palettes.size())throw std::invalid_argument("Invalid lit race car texture binding");
    renderer.upload((page&15)*64,(page>>4)*256,64,256,texels);
    for(unsigned bank=0;bank<3;++bank){auto palette=tinted_palette(color,std::span<const std::uint8_t,4>(lighting.data()+8-bank*4,4));
        renderer.upload(x,y+bank*4,64,4,palette);}
}
ArcadeCars::ArcadeCars(const std::filesystem::path& data):archive_(read_file(data/"CARCADE.DAT")) {
    if(archive_.entries().size()!=80) throw std::runtime_error("Unsupported CARCADE archive");
}
unsigned ArcadeCars::pair_count() const {return static_cast<unsigned>(archive_.entries().size()/2);}
CarAsset ArcadeCars::load_pair(unsigned pair) const {
    if(pair>=pair_count()) throw std::out_of_range("Car archive pair");
    return {CarTexture::decode(archive_.extract(pair*2)),CarModel::decode(archive_.extract(pair*2+1))};
}
CarAsset ArcadeCars::load(unsigned maker,unsigned model) const {
    if(maker>=10 || model>=native_car_counts[maker]) throw std::out_of_range("Arcade car selection");
    return load_pair(native_car_first_entries[maker]/2+native_car_slots[maker*4+model]);
}
}
