#include "simulation_logo.hpp"
#include <stdexcept>
namespace turismo {
namespace {
#include "generated/native/simulation_logo_tables.hpp"
unsigned word32(std::span<const std::uint8_t> b,unsigned at){if(at>b.size() || b.size()-at<4)throw std::invalid_argument("Truncated icon TIM");unsigned v=0;for(unsigned i=0;i<4;++i)v|=unsigned(b[at+i])<<(i*8);return v;}
}
SimulationLogo::SimulationLogo(PrimitiveRenderer& renderer,SimulationResources& resources):renderer_(renderer),resources_(resources){
    auto system=resources.image_bytes("system.tim");std::size_t offset=0;
    // US load_menu_icons: 18 is the cursor (simulation_screen) and 22 the
    // environment map (simulation_preview); both own their uploads.
    for(unsigned i=0;i<=23;++i){auto bytes=std::span(system).subspan(offset);if(word32(bytes,0)!=16 || word32(bytes,4)!=8)throw std::invalid_argument("Invalid system icon");
        auto palette=word32(bytes,8);if(palette<12 || palette>bytes.size()-8)throw std::invalid_argument("Invalid icon palette");
        auto pixels=word32(bytes,8+palette);auto size=std::uint64_t(8)+palette+pixels;if(pixels<12 || size>bytes.size())throw std::invalid_argument("Invalid icon pixel data");
        if(i!=18 && i!=22){auto c=simulation_icon_coords[i];renderer_.upload_tim(bytes.first(size),c[0]|(c[1]<<16),c[2]|(c[3]<<16));}
        offset+=size;
    }
}
void SimulationLogo::load(std::string_view code,unsigned language){
    if(code.size()!=5)throw std::invalid_argument("Invalid car logo code");
    auto prefix=std::string(code.substr(0,4));bool alternate=language==0 && (code[0]=='h' || code[0]=='H');
    auto filename=prefix+(alternate?"a.tim":".tim");
    if(filename==filename_)return;
    // Some database-only models have no logo in the supplied image catalog.
    // Clear the previous model instead of showing its badge or aborting the menu.
    if(!resources_.has_image(filename)){filename_.clear();icon_=-1;offset_=0;return;}
    auto bytes=resources_.image_bytes(filename);renderer_.upload_tim(bytes,640|(486<<16),960|(464<<16));
    icon_=-1;offset_=0;auto table=alternate?std::span<const SimulationLogoEntry>(simulation_alt_logos):std::span<const SimulationLogoEntry>(simulation_logos);
    for(auto entry:table)if(prefix==entry.prefix){icon_=entry.icon;offset_=entry.offset;break;}
    filename_=std::move(filename);
}
void SimulationLogo::draw(int x,int y,unsigned brightness){
    if(filename_.empty())return;
    unsigned shade=(1280*brightness/100)&255,rgb=shade|(shade<<8)|(shade<<16);
    auto sprite=[&](int sx,int sy,unsigned uv,unsigned size){const unsigned mode=0xe100025f;renderer_.submit({&mode,1});
        const unsigned packet[]={0x64000000u|rgb,unsigned(std::uint16_t(sx))|(unsigned(std::uint16_t(sy))<<16),uv,size};renderer_.submit(packet);};
    // draw_menu_icon was prepended after the model logo in the original OT.
    if(icon_>=0){auto c=simulation_icon_coords[icon_];sprite(x+offset_,y,((c[2]-960)*4&255)|((c[3]&255)<<8)|(((c[0]>>4)|(c[1]<<6))<<16),c[4]|(c[5]<<16));}
    sprite(x,y,0x79a8d000,0x00300100);
}
void SimulationLogo::icon(int x,int y,unsigned index,unsigned brightness){
    // US draw_menu_icon: opaque modulated SPRT on texture page 0x25f.
    if(index>=std::size(simulation_icon_coords) || index==22 || index>=24)throw std::invalid_argument("Unsupported menu icon");
    auto c=simulation_icon_coords[index];unsigned shade=(1280*brightness/100)&255,rgb=shade|(shade<<8)|(shade<<16);
    const unsigned mode=0xe100025f,packet[]={0x64000000u|rgb,unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y))<<16),
        ((c[2]-960)*4&255)|((c[3]&255)<<8)|(((c[0]>>4)|(c[1]<<6))<<16),c[4]|(c[5]<<16)};
    renderer_.submit({&mode,1});renderer_.submit(packet);
}
}
