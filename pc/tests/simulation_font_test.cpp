#include "simulation_font.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
extern "C" {
#include "../../src/GTMENU/menu_font.h"
extern unsigned simulation_font0_glyphs[],simulation_font1_glyphs[];
extern unsigned *simulation_font0_kerns[],*simulation_font1_kerns[];
int measure_kerned_string(MenuFont*,char*);
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need captures");PrimitiveRenderer renderer;SimulationFont font(renderer);Platform platform;
    unsigned pairs=0;for(unsigned f=0;f<2;++f){MenuFont reference{};reference.glyphs=reinterpret_cast<MenuFontGlyph*>(f?simulation_font1_glyphs:simulation_font0_glyphs);reference.kerning=f?simulation_font1_kerns:simulation_font0_kerns;
        for(unsigned a=1;a<128;++a)for(unsigned b=1;b<128;++b){char pair[]={char(a),char(b),0};check(font.width(f,pair)==measure_kerned_string(&reference,pair),"Original kerning mismatch");++pairs;}
        check(font.width(f,"")==0,"Empty width");
        auto end=font.draw(f,20,40+f*60,"Toyota Supra RZ 1997");check(end==20+font.width(f,"Toyota Supra RZ 1997"),"Rendered pen advance");
        check(font.draw(f,20,160+f*50,"p.")==20+font.width(f,"p.")+6,"US p-period spacing");
    }
    font.amount(0,310,300,10000);font.amount(1,610,350,2000000000u);
    const unsigned clip=0xe4000000u|639|(479<<10);renderer.submit({&clip,1});
    auto image=renderer.read_display(0,0,640,480);unsigned visible=0;for(auto p:image.pixels)if(p&0xffffff)++visible;check(visible>1000,"No glyph pixels rendered");
    std::filesystem::create_directories(argv[1]);platform.present(image);platform.save_frame(std::filesystem::path(argv[1])/"fonts.bmp");
    bool rejected=false;try{font.width(2,"A");}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid font accepted");
    std::cout<<"PASS: "<<pairs<<" ASCII pairs match original C widths, US draw spacing, amount rendering and native 640x480 capture\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
