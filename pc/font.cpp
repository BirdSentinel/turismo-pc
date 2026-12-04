#include "font.hpp"
#include <stdexcept>

extern "C" {
extern unsigned int font0_glyphs[], font1_glyphs[], font2_glyphs[], font3_glyphs[];
extern unsigned int *font0_kerns[], *font1_kerns[], *font2_kerns[], *font3_kerns[];
extern const unsigned char native_font_atlas[];
extern const unsigned int native_font_atlas_size;
}
namespace turismo {
namespace {
const unsigned* const glyphs[] = {font0_glyphs,font1_glyphs,font2_glyphs,font3_glyphs};
unsigned* const* const kerns[] = {font0_kerns,font1_kerns,font2_kerns,font3_kerns};
void validate(unsigned font, std::string_view text) {
    if (font >= 4) throw std::invalid_argument("Invalid bitmap font");
    if (text.find('\0') != std::string_view::npos) throw std::invalid_argument("Embedded zero in font string");
    if (text.size() > 65536) throw std::invalid_argument("Font string too long");
}
int advance(unsigned font, unsigned c, unsigned next) {
    return int((glyphs[font][c*2+1] >> 16) & 255) + 1
         - int((kerns[font][c][next>>3] >> ((next&7)*4)) & 15);
}
}
BitmapFont::BitmapFont(PrimitiveRenderer& renderer,unsigned page):BitmapFont(renderer,{native_font_atlas,native_font_atlas_size},page){}
BitmapFont::BitmapFont(PrimitiveRenderer& renderer,std::span<const std::uint8_t> compressed,unsigned page) : renderer_(renderer), page_(page) {
    if (page > 31) throw std::invalid_argument("Invalid font texture page");
    auto atlas = decompress_lz(compressed, 32768);
    std::vector<std::uint16_t> words(16384);
    for (std::size_t i=0; i<words.size(); ++i) words[i] = atlas[2*i] | (atlas[2*i+1]<<8);
    unsigned tx=(page&15)*64, ty=(page>>4)*256;
    renderer_.upload(tx,ty,64,256,words);
    clut_ = (tx>>4) | (ty<<6);
}
int BitmapFont::draw_mono(unsigned font,int x,int y,std::string_view text,unsigned rgb,int spacing){
    validate(font,text);constexpr int pitch[]={6,8,12,24};
    std::vector<std::array<std::uint32_t,4>> packets;
    for(unsigned char c:text){auto w0=glyphs[font][c*2],w1=glyphs[font][c*2+1];
        if(w0>>24){int dx=x+(w1&255),dy=y+int((w1>>8)&255)-4;
            packets.push_back({0x64000000u|(rgb&0xffffff),(unsigned(dx)&65535)|(unsigned(dy)<<16),
                (w0&65535)|((clut_+font*64)<<16),((w0>>16)&255)|((w0>>24)<<16)});
        }
        x+=spacing?spacing:pitch[font];
    }
    std::uint32_t mode=0xe1000000u|page_|32;renderer_.submit({&mode,1});
    for(auto it=packets.rbegin();it!=packets.rend();++it)renderer_.submit(*it);
    return x;
}
int BitmapFont::width(unsigned font, std::string_view text) const {
    validate(font,text);
    int result=0;
    for (std::size_t i=0;i<text.size();++i)
        result += advance(font,static_cast<unsigned char>(text[i]),i+1<text.size()?static_cast<unsigned char>(text[i+1]):0);
    return result;
}
int BitmapFont::draw(unsigned font, int x, int y, std::string_view text, unsigned rgb, bool semitransparent, int spacing) {
    validate(font,text);
    std::vector<std::array<std::uint32_t,4>> packets;
    for (std::size_t i=0;i<text.size();++i) {
        unsigned c=static_cast<unsigned char>(text[i]), w0=glyphs[font][c*2], w1=glyphs[font][c*2+1];
        unsigned height=w0>>24;
        if (height) {
            int glyph_y=y+int((w1>>8)&255)-4;
            packets.push_back({(semitransparent?0x66000000u:0x64000000u)|(rgb&0xffffff),
                (unsigned(x)&65535)|(unsigned(glyph_y)<<16),
                (w0&65535)|((clut_+font*64)<<16), ((w0>>16)&255)|(height<<16)});
        }
        x += advance(font,c,i+1<text.size()?static_cast<unsigned char>(text[i+1]):0)+spacing-1;
    }
    std::uint32_t mode=0xe1000000 | page_ | 32; // Original font atlas uses additive semi-transparency.
    renderer_.submit({&mode,1});
    // Original font packets prepend to the same ordering-table bucket.
    for (auto it=packets.rbegin();it!=packets.rend();++it) renderer_.submit(*it);
    return x;
}
}
