#include "simulation_font.hpp"
#include <stdexcept>
#include <string>
extern "C" {
extern unsigned simulation_font0_glyphs[],simulation_font1_glyphs[];
extern unsigned *simulation_font0_kerns[],*simulation_font1_kerns[];
extern const unsigned char simulation_font_atlas[];
extern const unsigned simulation_font_atlas_size;
}
namespace turismo {
namespace {
const unsigned* glyphs[]={simulation_font0_glyphs,simulation_font1_glyphs};
unsigned* const* kerns[]={simulation_font0_kerns,simulation_font1_kerns};
void validate(unsigned font,std::string_view text){if(font>1 || text.size()>65536 || text.find('\0')!=text.npos)throw std::invalid_argument("Invalid Simulation font text");}
int advance(unsigned font,unsigned c,unsigned next){return int((glyphs[font][c*2+1]>>16)&255)+1-int((kerns[font][c][next>>3]>>((next&7)*4))&15);}
}
SimulationFont::SimulationFont(PrimitiveRenderer& renderer,unsigned page):renderer_(renderer),page_(page){
    if(page>31)throw std::invalid_argument("Invalid Simulation font texture page");
    auto atlas=decompress_lz({simulation_font_atlas,simulation_font_atlas_size},32768);std::vector<std::uint16_t> pixels(16384);
    for(unsigned i=0;i<pixels.size();++i)pixels[i]=atlas[i*2]|(unsigned(atlas[i*2+1])<<8);
    auto x=(page&15)*64,y=(page>>4)*256;clut_=(x>>4)|(y<<6);renderer_.upload(x,y,64,256,pixels);
}
int SimulationFont::width(unsigned font,std::string_view text)const{
    validate(font,text);int width=0;for(unsigned i=0;i<text.size();++i)width+=advance(font,static_cast<unsigned char>(text[i]),i+1<text.size()?static_cast<unsigned char>(text[i+1]):0);return width;
}
int SimulationFont::draw(unsigned font,int x,int y,std::string_view text,unsigned rgb){
    validate(font,text);std::vector<std::array<std::uint32_t,4>> packets;
    for(unsigned i=0;i<text.size();++i){auto c=static_cast<unsigned char>(text[i]);auto w0=glyphs[font][c*2],w1=glyphs[font][c*2+1];
        if(w0>>24)packets.push_back({0x64000000u|(rgb&0xffffff),unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y+int((w1>>8)&255)-4))<<16),
            (w0&65535)|((clut_+font*64)<<16),((w0>>16)&255)|((w0>>24)<<16)});
        auto next=i+1<text.size()?static_cast<unsigned char>(text[i+1]):0;
        if((next>=128 && next<152) || c>=128)x+=1+((w1>>16)&255);
        else{x+=advance(font,c,next);if((c|32)=='p' && next=='.')x+=6;}
    }
    const unsigned mode=0xe1000000u|page_|32;renderer_.submit({&mode,1});
    for(auto it=packets.rbegin();it!=packets.rend();++it)renderer_.submit(*it);return x;
}
void SimulationFont::amount(unsigned font,int right,int y,std::uint32_t credits,unsigned rgb){
    validate(font,{});auto text=std::to_string(credits);for(int i=int(text.size())-3;i>0;i-=3)text.insert(i,",");
    int width=0;for(char c:text)width+=c==','?4:font==0?14:24;int pen=right-width;
    const unsigned mode=0xe1000000u|page_|32;renderer_.submit({&mode,1});
    for(unsigned char c:text){if(c==',')pen-=6;auto w0=glyphs[font][c*2],w1=glyphs[font][c*2+1];
        const unsigned packet[]={0x64000000u|(rgb&0xffffff),unsigned(std::uint16_t(pen+int(w1&255)))|(unsigned(std::uint16_t(y+int((w1>>8)&255)-4))<<16),
            (w0&65535)|((clut_+font*64)<<16),((w0>>16)&255)|((w0>>24)<<16)};
        if(w0>>24)renderer_.submit(packet);pen+=c==','?10:font==0?14:22;
    }
}
}
