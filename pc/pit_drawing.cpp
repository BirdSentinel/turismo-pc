#include "pit_drawing.hpp"
#include "generated/native/pit_labels.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
void scroll_menu_draw(int,void*,int,int,int,int,int,int);
void choice_draw(int,Choice*,int,int,int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*),draw_text_kerned(int,int,int,const char*,int),font_text_width_spaced(int,const char*,int);
int native_results_menu_palette_color_gtmain(int,int);
extern signed char blink_on,g_gtos_ui_pulse_frame;
}
namespace turismo {
PitDrawing::PitDrawing(PrimitiveRenderer& renderer,const std::filesystem::path& data):drawing(renderer,read_file(data/"GAMEFONT.DAT")),
    messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)),pit_text_(Archive(read_file(data/"PITMENU.DAT")).extract(24)){}
const char* PitDrawing::text(bool pit,unsigned offset)const{
    const auto& bytes=pit?pit_text_:messages_;
    if(offset>=bytes.size() || std::find(bytes.begin()+offset,bytes.end(),0)==bytes.end())throw std::runtime_error("Invalid pit menu text offset");
    return reinterpret_cast<const char*>(bytes.data()+offset);
}
void PitDrawing::draw(const PitMenu& menu,std::string_view car,std::string_view course,unsigned frame){
    bool final=menu.before_final();auto scroll=menu.scroll();std::array<ScrollMenuItem,5> items;
    const unsigned labels[]={pit_offset_g_gtmain_str_start_qualify_prompt+(final?0x151u:0x137u),pit_offset_k_gtmain_mc_files_free_fmt+0x30,
        pit_offset_k_gtmain_mc_files_free_fmt+0x12,pit_offset_g_gtmain_str_start_qualify_prompt+(final?0x18fu:0x17au),pit_offset_g_rpl_lbl_4};
    for(unsigned i=0;i<5;++i){items[i]=scroll.items[i];items[i].data=const_cast<char*>(text(false,labels[i]));}scroll.items=items.data();
    const unsigned helps[]={final?0x3b0u:0x3a0u,pit_help_base+0x52,pit_help_base+0x17,final?0x442u:0x428u,final?0x414u:0x3f9u};
    Choice choice{};auto* current=menu.choice();if(current){choice=*current;
        auto base=pit_offset_g_gtmain_str_start_qualify_prompt;
        if(menu.submenu()==2 || menu.submenu()==3){choice.title=const_cast<char*>(text(false,base-0x3b));choice.options[0]=const_cast<char*>(text(false,base-0x2e));choice.options[1]=const_cast<char*>(text(false,base-0x2b));}
        else {choice.title=const_cast<char*>(text(false,base+(menu.submenu()==1?(final?0x1c:0):(final?0x57:0x3b))));choice.options[0]=const_cast<char*>(text(false,base+0x32));choice.options[1]=const_cast<char*>(text(false,base+0x36));}
        // Input advances the slide. Draw a temporary copy at that same phase.
        if(choice.countdown>0)++choice.countdown;
    }
    std::string car_name(car),course_name(course);if(course_name.starts_with("ARCADE "))course_name.erase(0,7);
    g_gtos_ui_pulse_frame=frame%17;blink_on=((0x00ffffffu>>(frame%33 &31))&1);
    drawing.render([&]{auto title=text(true,final?0x43:0x26);bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);
        bmp_font_draw_string(16,(320-drawing.font.width(3,title))/2,17,title);
        scroll_menu_draw(32,&scroll,74,80,0,255,0,0);
        if(current)choice_draw(32,&choice,160,192,255,menu.submenu()==4?0:1,0,0);
        else {auto help=text(true,helps[menu.selected()]);bmp_font_select(2);font_set_code(2);bmp_font_set_color(0x7f7f7f);
            draw_text_kerned(32,160-font_text_width_spaced(2,help,0)/2,191,help,0);}
        bmp_font_select(1);font_set_code(0);bmp_font_set_color(native_results_menu_palette_color_gtmain(7,127));
        draw_text_kerned(32,160-font_text_width_spaced(1,car_name.c_str(),0)/2,44,car_name.c_str(),0);
        draw_text_kerned(32,160-font_text_width_spaced(1,course_name.c_str(),0)/2,52,course_name.c_str(),0);
    });
}
}
