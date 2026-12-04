#include "quick_drawing.hpp"
#include "generated/native/quick_tables.hpp"
#include "generated/native/quick_labels.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
extern void (*native_quick_preview_callback)(int,int,int,int,int,int,int,int);
unsigned char native_quick_g_gtmain_us_session_options_block[16]{};
char* native_quick_g_gtmain_locale_text_bank_off_on=nullptr;
char* native_quick_g_gtmain_str_menu_ghost=nullptr;
short native_quick_g_gtmain_player_car_ids[6]{};
int native_quick_quick_menu_draw(int,int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
extern signed char g_gtos_ui_pulse_frame;
}
namespace {
thread_local const std::function<void(int,int,int,int,int)>* preview=nullptr;
thread_local const char* car_name=nullptr;
thread_local const char* course_name=nullptr;
void preview_bridge(int ot,int x,int y,int yaw,int focal,int,int,int){(*preview)(ot,x,y,yaw,focal);}
}
extern "C" {
int native_quick_car_name_by_index(int){return reinterpret_cast<int>(car_name);}
int native_quick_course_name_by_index(int){return reinterpret_cast<int>(course_name);}
char* native_quick_strip_arcade_course_prefix(char* text){return std::strncmp(text,"ARCADE ",7)==0?text+7:text;}
}
namespace turismo {
QuickDrawing::QuickDrawing(PrimitiveRenderer& renderer,const std::filesystem::path& data)
    :drawing(renderer,read_file(data/"GAMEFONT.DAT")),messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)){}
const char* QuickDrawing::text(unsigned offset) const{
    if(offset>=messages_.size() || std::find(messages_.begin()+offset,messages_.end(),0)==messages_.end())throw std::runtime_error("Invalid quick menu text offset");
    return reinterpret_cast<const char*>(messages_.data()+offset);
}
void QuickDrawing::draw(QuickMenu& menu,std::string_view car,std::string_view course,unsigned frame,const std::function<void(int,int,int,int,int)>& render_car){
    if(preview || !render_car)throw std::logic_error("Invalid/nested quick menu rendering");
    auto state=menu.state();auto scroll=*state.menu;std::array<ScrollMenuItem,7> items{};
    auto labels=state.kind<3?quick_challenge_labels:state.kind==6?(state.has_next_session?quick_championship_next_labels:quick_championship_end_labels):menu.before_race()?quick_start_labels:state.kind==3?quick_single_race_labels:(state.kind==4 || state.kind==7)?quick_time_attack_labels:state.kind==5?quick_2p_vs_labels:quick_hifi_labels;
    for(unsigned i=0;i<unsigned(scroll.count);++i){items[i]=scroll.items[i];items[i].data=const_cast<char*>(text(labels[i]));}
    scroll.items=items.data();state.menu=&scroll;
    std::string car_storage(car),course_storage(course);car_name=car_storage.c_str();course_name=course_storage.c_str();
    native_quick_g_gtmain_quick_menu_state=state;
    native_quick_g_gtmain_us_session_options_block[12]=!menu.ghost_visible();
    native_quick_g_gtmain_locale_text_bank_off_on=const_cast<char*>(text(0));
    native_quick_g_gtmain_str_menu_ghost=const_cast<char*>(text(quick_offset_g_gtmain_str_menu_ghost));
    preview=&render_car;native_quick_preview_callback=preview_bridge;g_gtos_ui_pulse_frame=frame%17;
    struct Reset {~Reset(){preview=nullptr;car_name=course_name=nullptr;native_quick_preview_callback=nullptr;
        native_quick_g_gtmain_quick_menu_state.menu=nullptr;}} reset;
    drawing.render([&]{constexpr unsigned speed_titles[]={quick_offset_g_gtmain_us_str_challenge_400m,quick_offset_g_gtmain_us_str_challenge_1000m,quick_offset_g_gtmain_str_challenge_max_speed_or_eu_rpm};
        auto title=text(state.kind<3?speed_titles[state.kind]:state.kind==6?quick_offset_CHAMPIONSHIP_TITLE+0xd8:quick_offset_g_gtmain_us_str_end_menu_base+(state.kind==3?5:state.kind==4?0x16:state.kind==5?0x27:state.kind==7?0x38:0x49));
        // Quick-menu descriptor colours: challenge 22, single race 12, time attack 13,
        // 2P battle 14, championship 23, time trial 4, Hi-Fi 24 (all flags 0x200).
        constexpr int palettes[]={22,22,22,12,13,14,23,4,24};
        draw_menu_header(drawing,title,0x200,palettes[std::min<unsigned>(state.kind,8)]);
        native_quick_quick_menu_draw(32,0,0,0,255);
    });
    menu.state().menu->scroll_direction=scroll.scroll_direction;menu.state().menu->scroll_timer=scroll.scroll_timer;
}
}
