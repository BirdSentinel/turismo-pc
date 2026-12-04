#include "font.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
extern "C" int font_string_width_gtos(int, char*);
using namespace turismo;
void check(bool value,const char* message) { if(!value) throw std::runtime_error(message); }
int main(int argc,char** argv) {
    try {
        PrimitiveRenderer renderer;
        BitmapFont font(renderer);
        const std::uint32_t clip=0xe4000000u | 319 | (239<<10);
        renderer.submit({&clip,1});
        // Exhaust every nonzero byte pair, including Western extended glyphs.
        // The reference is compiled directly from the original C width routine.
        for(unsigned f=0;f<4;++f) {
            check(font.width(f,"")==0,"Empty width");
            for(unsigned a=1;a<256;++a) for(unsigned b=1;b<256;++b) {
                char text[]={char(a),char(b),0};
                check(font.width(f,text)==font_string_width_gtos(f,text),"Original kerning mismatch");
            }
            std::string text="Arcade Race  Time Trial  0123456789";
            int y=24+f*45;
            check(font.draw(f,8,y,text)==8+font.width(f,text),"Draw advance mismatch");
        }
        auto image=renderer.read_display(0,0,320,240);
        unsigned lit=0;
        for(auto p:image.pixels) lit += (p&0xffffff)!=0;
        check(lit>1000,"Font atlas failed to produce glyphs");
        bool rejected=false;
        try { font.width(4,"x"); } catch(const std::invalid_argument&) { rejected=true; }
        check(rejected,"Invalid font accepted");
        if(argc>1) {
            Platform platform("Original native bitmap fonts");
            platform.present(image);
            platform.save_frame(argv[1]);
        }
        std::cout<<"PASS: four original bitmap fonts render; all 260100 byte-pair widths match original C kerning.\n";
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
