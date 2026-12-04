#include "speed_record_menu.hpp"
#include "generated/native/quick_labels.hpp"
#include <cstring>
extern "C" {
#include "../include/menu_input.h"
char *native_speed_list_g_gtmain_menu_runner_ptr=nullptr,*native_speed_list_g_gtmain_menu_work_area=nullptr,*native_speed_list_g_gtos_frontend_scroll_state=nullptr;
char native_speed_list_g_gtmain_quick_menu_kind=0;
int native_speed_list_challenge_records_update(void),native_speed_list_challenge_records_draw(int,int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
extern signed char g_gtos_ui_pulse_frame,blink_on;
}
namespace {thread_local turismo::SpeedRecordStep* active=nullptr;thread_local turismo::MenuRenderer* target=nullptr;thread_local const turismo::RecordDrawing* drawing=nullptr;}
extern "C" {
void native_speed_list_menu_bgm_poll(void){}
void native_speed_list_menu_play_sfx_gtmain(int id){active->sounds.push_back(id);}
void native_speed_list_draw_record_row(int ot,int rank,int count,int x,int y,int fade,const RecordEntry* entry,int,int,int flags,int full){drawing->entry(ot,rank,count,x,y,fade,*entry,flags,full!=0);}
void native_speed_list_draw_vertical_gradient(int ot,int x,int y,int w,int h,int bright,unsigned char r0,unsigned char g0,unsigned char b0,unsigned char r1,unsigned char g1,unsigned char b1){
    auto xy=[](int x,int y){return unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y))<<16);};
    auto rgb=[&](unsigned r,unsigned g,unsigned b){return ((r*bright)>>8)|(((g*bright)>>8)<<8)|(((b*bright)>>8)<<16);};
    auto top=rgb(r0,g0,b0),bottom=rgb(r1,g1,b1);std::array<std::uint32_t,8> packet{0x38000000u|top,xy(x,y),top,xy(x+w,y),bottom,xy(x,y+h),bottom,xy(x+w,y+h)};
    auto* renderer=target;renderer->enqueue(ot,[renderer,packet]{renderer->renderer.submit(packet);});
}
}
namespace turismo {
SpeedRecordMenu::SpeedRecordMenu(const std::filesystem::path& data,const SystemData& system,std::span<const std::uint8_t> table,unsigned kind):kind_(kind),drawing_(data,system){
    if(kind>2 || table.size()!=20*28)throw std::invalid_argument("Invalid speed records");
    static_assert(sizeof(RecordEntry)==28);std::memcpy(records_.data(),table.data(),table.size());
    auto messages=Archive(read_file(data/"MESSAGES.DAT")).extract(6);
    constexpr unsigned offsets[]={quick_offset_g_gtmain_us_str_challenge_400m+66,quick_offset_g_gtmain_us_str_challenge_1000m+68,quick_offset_g_gtmain_str_challenge_max_speed_or_eu_rpm+70};
    auto at=offsets[kind];if(at>=messages.size())throw std::invalid_argument("Missing speed records title");auto end=std::find(messages.begin()+at,messages.end(),0);
    if(end==messages.end())throw std::invalid_argument("Unterminated speed records title");title_.assign(messages.begin()+at,end);
    for(auto& row:rows_){row.flags=8;row.data=const_cast<char*>("");}
    // Original GTOS frontend_scroll_state, populated by challenge_records_init.
    list_={20,0,4,16,rows_.data(),1,16,18,1,0,0,0};
}
SpeedRecordStep SpeedRecordMenu::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested speed records input");SpeedRecordStep step;InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;native_speed_list_g_gtmain_menu_runner_ptr=reinterpret_cast<char*>(&input);native_speed_list_g_gtos_frontend_scroll_state=reinterpret_cast<char*>(&list_);
    struct Reset{~Reset(){active=nullptr;native_speed_list_g_gtmain_menu_runner_ptr=native_speed_list_g_gtos_frontend_scroll_state=nullptr;}}reset;
    step.back=native_speed_list_challenge_records_update()!=0;return step;
}
void SpeedRecordMenu::draw(MenuRenderer& renderer,unsigned frame){
    if(target)throw std::logic_error("Nested speed records draw");struct Table {unsigned char count;const void* data;} table{20,records_.data()};
    target=&renderer;drawing=&drawing_;native_speed_list_g_gtmain_menu_work_area=reinterpret_cast<char*>(&table);native_speed_list_g_gtos_frontend_scroll_state=reinterpret_cast<char*>(&list_);native_speed_list_g_gtmain_quick_menu_kind=kind_;
    struct Reset{~Reset(){target=nullptr;drawing=nullptr;native_speed_list_g_gtmain_menu_work_area=native_speed_list_g_gtos_frontend_scroll_state=nullptr;}}reset;
    g_gtos_ui_pulse_frame=frame%16;blink_on=(frame%33)<24;
    renderer.render([&]{bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);
        bmp_font_draw_string(16,(320-renderer.font.width(3,title_))/2,17,title_.c_str());native_speed_list_challenge_records_draw(32,0,0,0,255);});
}
}
