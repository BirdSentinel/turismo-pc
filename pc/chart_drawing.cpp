#include "chart_drawing.hpp"
#include "generated/native/chart_labels.hpp"
#include <cstring>
#include <stdexcept>
namespace {thread_local turismo::MenuRenderer* drawing=nullptr;thread_local const GearChart* gears=nullptr;}
extern "C" {
char* native_chart_g_gtmain_unit_power_ps=nullptr;
char* native_chart_g_gtmain_unit_rpm_upper=nullptr;
char* native_chart_g_gtmain_us_str_rpm_label=nullptr;
char* native_chart_k_gtmain_gear_graph_gear_labels[7]{};
char native_chart_g_gtmain_car_specs[386]{};
void native_chart_dyno_chart_draw(int,int,int,int,DynoData*,int,int,int,int,int,int,int);
void native_chart_gear_chart_draw(int,int,int,int,int,int,int);
void font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
void native_chart_car_calc_gear_chart(void*,void* out){std::memcpy(out,gears,sizeof(*gears));}
void native_chart_draw_text_fixed_pitch(int ot,int x,int y,const char* text,int pitch,int face){
    for(;*text;++text,x+=pitch){char glyph[]={*text,0};int width=drawing->font.width(face,glyph);
        bmp_font_draw_string(ot,x+((pitch-width)>>1),y,glyph);}
}
void native_chart_draw_line_f2(int ot,const short* r,unsigned color){
    auto xy=[](short x,short y){return unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y))<<16);};
    std::array<std::uint32_t,3> packet{0x40000000u|(color&0x02ffffffu),xy(r[0],r[1]),xy(r[2],r[3])};
    auto* renderer=&drawing->renderer;drawing->enqueue(ot,[renderer,packet]{renderer->submit(packet);});
}
}
namespace turismo {
ChartDrawing::ChartDrawing(const std::filesystem::path& data):messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)){}
void ChartDrawing::bind(){
    auto label=[&](unsigned at){if(at>=messages_.size())throw std::runtime_error("Chart label outside locale bank");return reinterpret_cast<char*>(messages_.data()+at);};
    native_chart_g_gtmain_unit_power_ps=label(chart_offset_g_gtmain_unit_power_ps);
    native_chart_g_gtmain_unit_rpm_upper=label(chart_offset_g_gtmain_unit_rpm_upper);
    native_chart_g_gtmain_us_str_rpm_label=label(chart_offset_g_gtmain_us_str_rpm_label);
    const unsigned offsets[]={chart_offset_g_gear_label_1,chart_offset_g_gear_label_2,chart_offset_g_gear_label_3,chart_offset_g_gear_label_4,chart_offset_g_gear_label_5,chart_offset_g_gear_label_6};
    for(unsigned i=0;i<6;++i)native_chart_k_gtmain_gear_graph_gear_labels[i]=label(offsets[i]);
    static char empty[]= "";native_chart_k_gtmain_gear_graph_gear_labels[6]=empty;
}
void ChartDrawing::dyno(MenuRenderer& renderer,CarCharts charts,int x,int y){
    bind();drawing=&renderer;struct Reset{~Reset(){drawing=nullptr;}}reset;
    renderer.render([&]{font_set_code(0);native_chart_dyno_chart_draw(16,x,y,255,&charts.dyno,255,x-36,y+20,x-36,y+52,1,1);});
}
void ChartDrawing::gears(MenuRenderer& renderer,const CarCharts& charts,int selected,int x,int y){
    bind();drawing=&renderer;::gears=&charts.gears;struct Reset{~Reset(){drawing=nullptr;::gears=nullptr;}}reset;
    renderer.render([&]{font_set_code(0);native_chart_gear_chart_draw(16,x,y,255,selected,x-144,y+8);});
}
void ChartDrawing::comparison(MenuRenderer& renderer,CarCharts base,const CarCharts* selected){
    bind();drawing=&renderer;struct Reset{~Reset(){drawing=nullptr;}}reset;
    renderer.render([&]{font_set_code(0);
        native_chart_dyno_chart_draw(16,176,80,255,&base.dyno,63,140,138,140,166,1,selected?0:1);
        if(selected){base.dyno.curve=selected->dyno.curve;
            native_chart_dyno_chart_draw(16,176,80,255,&base.dyno,255,140,138,140,166,0,1);}
    });
}
}
