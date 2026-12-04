#include "result_drawing.hpp"
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <stdexcept>
extern "C" {
char* native_results_g_gtmain_str_results_title=nullptr;
char* native_results_g_gtmain_loc_string_block=nullptr;
char* native_results_g_gtmain_str_total_time=nullptr;
const char *native_results_g_gtmain_us_str_lap_caption=nullptr,*native_results_g_gtmain_us_str_new_record_caption=nullptr;
char* native_results_g_gtmain_west_rank_ordinal_ptrs[6]{};
char native_results_k_gtmain_podium_rank_color_table[4][4]={{2,2,3,3},{6,6,3,3},{0,4,0,4},{6,6,6,6}};
signed char native_results_g_gtmain_us_result_lap_color_index=0;
int native_results_result_screen_draw(int,int,int,int,int);
int native_results_vs_result_draw(int,int,int,int,int);
int native_results_speed_test_result_draw(int,int,int,int,int);
char* native_results_format_race_time(char*,unsigned);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
}
namespace {
thread_local const std::function<void(int,int,int,int,int)>* car_preview=nullptr;
}
extern "C" void native_results_draw_car_preview(int ot,int x,int y,int yaw,int focal,int,int,int){(*car_preview)(ot,x,y,yaw,focal);}
namespace turismo {
ResultDrawing::ResultDrawing(PrimitiveRenderer& renderer,const std::filesystem::path& data)
    :drawing(renderer,read_file(data/"GAMEFONT.DAT")),messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)){}
const char* ResultDrawing::text(unsigned offset) const{
    if(offset>=messages_.size() || std::find(messages_.begin()+offset,messages_.end(),0)==messages_.end())throw std::runtime_error("Invalid result message offset");
    return reinterpret_cast<const char*>(messages_.data()+offset);
}
void ResultDrawing::draw(const ResultSequence& sequence,std::string_view car,std::string_view course,
                         std::span<const unsigned> laps,unsigned total,unsigned best_lap,
                         const std::function<void(int,int,int,int,int)>& preview){
    bool speed=sequence.state().mode==3 || sequence.state().mode==4;
    if((!speed && sequence.state().mode!=2 && laps.size()!=sequence.state().lap_count) || !preview)throw std::invalid_argument("Result rendering inputs");
    if(car_preview || native_results_g_gtmain_menu_work_area)throw std::logic_error("Nested result render");
    auto state=sequence.state();std::string car_name(car),course_name(course);
    state.car_name=car_name.data();state.course_name=course_name.data();state.scroll.items=state.items;
    for(unsigned i=0;i<laps.size();++i){native_results_format_race_time(state.lap_text[i],laps[i]);state.lap_record[i]=(state.new_record&1) && laps[i]==best_lap;}
    native_results_format_race_time(state.total_text,total);
    if(state.mode==3)std::snprintf(state.total_text,sizeof(state.total_text),text(0xb26),total>10000?9999:total);
    if(speed)course_name.clear();
    state.course_name=course_name.data();native_results_g_gtmain_loc_string_block=reinterpret_cast<char*>(messages_.data());
    // US msg_dat loads language bank 6 at g_gtmain_loc_string_block;
    // result title is +0x6c3, captions +0x719 / +0x72a in that block.
    native_results_g_gtmain_str_results_title=const_cast<char*>(text(0x6c3));
    native_results_g_gtmain_us_str_lap_caption=text(0x719);
    native_results_g_gtmain_us_str_new_record_caption=text(0x72a);
    native_results_g_gtmain_str_total_time=const_cast<char*>(text(0x6fb));
    static char ordinals[6][4]={"1st","2nd","3rd","4th","5th","6th"};
    for(unsigned i=0;i<6;++i)native_results_g_gtmain_west_rank_ordinal_ptrs[i]=ordinals[i];
    native_results_g_gtmain_us_result_lap_color_index=state.color_cycle;
    car_preview=&preview;native_results_g_gtmain_menu_work_area=reinterpret_cast<char*>(&state);
    struct Reset {~Reset(){car_preview=nullptr;native_results_g_gtmain_menu_work_area=nullptr;}} reset;
    drawing.render([&]{
        auto title=text(state.mode==2?0x73a+state.new_record*0x18:0x6c3+((speed?state.rank>=0:state.new_record!=0)?10:0));
        // vs_result_screen 14, speed_test_results_screen 22, result_screen 12 (flags 0x200).
        draw_menu_header(drawing,title,0x200,speed?22:state.mode==2?14:12);
        if(speed)native_results_speed_test_result_draw(32,0,0,0,255);else if(state.mode==2)native_results_vs_result_draw(32,0,0,0,255);else native_results_result_screen_draw(32,0,0,0,255);
    });
}
}
