#include "license_records_menu.hpp"
#include "license_records.hpp"
#include "license_description.hpp"
#include "generated/native/license_badges.hpp"
#include "generated/native/license_menu_labels.hpp"
#include "../include/texture_sprite.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
char* native_lic_records_g_gtmain_menu_runner_ptr=nullptr;
char* native_lic_records_g_gtmain_records_course_grid_state=nullptr;
char* native_lic_records_g_gtos_frontend_scroll_state=nullptr;
char* native_lic_records_g_gtmain_loc_string_block=nullptr;
RecordEntry (*native_lic_records_g_gtmain_license_records_group_ptr)[8]=nullptr;
TextureSprite native_lic_records_k_gtmain_license_tier_icons[4]{};
int native_lic_records_license_records_update(),native_lic_records_license_records_draw(int,int,int,int,int);
void native_lic_records_menu_bgm_poll(){}void native_lic_records_kanji_enable(){}
int font_text_width_spaced(int,const char*,int),draw_text_kerned(int,int,int,const char*,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
extern signed char blink_on,g_gtos_ui_pulse_frame;
}
namespace {thread_local turismo::LicenseRecordsStep* active=nullptr;thread_local turismo::MenuRenderer* painter=nullptr;thread_local const turismo::RecordDrawing* row_drawing=nullptr;thread_local char** labels=nullptr;}
extern "C" {
void native_lic_records_menu_play_sfx_gtmain(int id){active->sounds.push_back(id);}
void native_lic_records_play_sfx_pan_west(int id,int,int,int){active->sounds.push_back(id);}
int native_lic_records_license_test_names(){return reinterpret_cast<int>(labels);}
int native_lic_records_west_label_width(const char* label){return font_text_width_spaced(2,label,0);}
void native_lic_records_draw_west_label_if_enabled(int ot,int x,int y,const char* label){draw_text_kerned(ot,x,y+2,label,0);}
void native_lic_records_draw_record_row(int ot,int rank,int maximum,int x,int y,int brightness,const RecordEntry* record,int,int,int flags,int full){row_drawing->entry(ot,rank,maximum,x,y,brightness,*record,flags,full!=0,false);}
void native_lic_records_draw_vertical_gradient(int ot,int x,int y,int w,int h,int bright,unsigned char r0,unsigned char g0,unsigned char b0,unsigned char r1,unsigned char g1,unsigned char b1){
    auto xy=[](int x,int y){return unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y))<<16);};auto rgb=[&](unsigned r,unsigned g,unsigned b){return ((r*bright)>>8)|(((g*bright)>>8)<<8)|(((b*bright)>>8)<<16);};
    auto top=rgb(r0,g0,b0),bottom=rgb(r1,g1,b1);std::array<std::uint32_t,8> packet{0x38000000u|top,xy(x,y),top,xy(x+w,y),bottom,xy(x,y+h),bottom,xy(x+w,y+h)};
    auto* target=painter;target->enqueue(ot,[target,packet]{target->renderer.submit(packet);});
}
}
namespace turismo {
LicenseRecordsMenu::LicenseRecordsMenu(const std::filesystem::path& data,const SystemData& system,std::span<const std::uint8_t> save,unsigned group,unsigned test):messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)),drawing_(data,system){
    if(group>2 || test>7 || save.size()<license_records_offset+license_records_size)throw std::invalid_argument("Invalid license record menu");
    if(messages_.size()<=0x9a2 || std::find(messages_.begin()+0x9a2,messages_.end(),0)==messages_.end())throw std::runtime_error("Missing license session label");
    static_assert(sizeof(RecordEntry)==28);std::memcpy(records_.data(),save.data()+license_records_offset+group*8*8*28,sizeof(records_));
    PrimitiveRenderer scratch;LicenseDescription descriptions(scratch,data);
    for(unsigned i=0;i<8;++i){names_[i]=descriptions.title(group*8+i);name_ptrs_[i]=names_[i].data();rows_[i]={8,0,const_cast<char*>("")};}
    // Original frontend defaults + license_records_init's field assignments.
    tabs_={8,static_cast<char>(test),210,16,0,reinterpret_cast<char*>(items_.data()),0,static_cast<char>(test),0,0};
    list_={8,0,4,16,rows_.data(),1,18,8,1,0,0,0};
}
LicenseRecordsStep LicenseRecordsMenu::update(unsigned pressed,unsigned repeated){
    if(active)throw std::logic_error("Nested license record input");LicenseRecordsStep step;InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;native_lic_records_g_gtmain_menu_runner_ptr=reinterpret_cast<char*>(&input);native_lic_records_g_gtmain_records_course_grid_state=reinterpret_cast<char*>(&tabs_);native_lic_records_g_gtos_frontend_scroll_state=reinterpret_cast<char*>(&list_);
    struct Reset{~Reset(){active=nullptr;native_lic_records_g_gtmain_menu_runner_ptr=nullptr;native_lic_records_g_gtmain_records_course_grid_state=native_lic_records_g_gtos_frontend_scroll_state=nullptr;}}reset;
    step.back=native_lic_records_license_records_update()==1;return step;
}
void LicenseRecordsMenu::draw(MenuRenderer& renderer,unsigned frame){
    if(painter)throw std::logic_error("Nested license records drawing");painter=&renderer;row_drawing=&drawing_;labels=name_ptrs_.data();
    native_lic_records_g_gtmain_records_course_grid_state=reinterpret_cast<char*>(&tabs_);native_lic_records_g_gtos_frontend_scroll_state=reinterpret_cast<char*>(&list_);native_lic_records_g_gtmain_license_records_group_ptr=reinterpret_cast<RecordEntry (*)[8]>(records_.data());native_lic_records_g_gtmain_loc_string_block=reinterpret_cast<char*>(messages_.data());
    struct Reset{~Reset(){painter=nullptr;row_drawing=nullptr;labels=nullptr;native_lic_records_g_gtmain_records_course_grid_state=native_lic_records_g_gtos_frontend_scroll_state=native_lic_records_g_gtmain_loc_string_block=nullptr;native_lic_records_g_gtmain_license_records_group_ptr=nullptr;}}reset;
    renderer.renderer.upload_tim(license_badges,848|(256<<16),832|(256<<16));
    for(unsigned i=0;i<4;++i)native_lic_records_k_gtmain_license_tier_icons[i]={29,0,(0x4035u+i*64)<<16,16,16,16|(16<<16)};
    blink_on=(frame%33)<24;g_gtos_ui_pulse_frame=frame%16;
    renderer.render([&]{native_lic_records_license_records_draw(32,0,0,0,255);bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);auto* title=reinterpret_cast<const char*>(messages_.data()+license_menu_offset_g_gtmain_str_menu_records);bmp_font_draw_string(16,(320-renderer.font.width(3,title))/2,17,title);});
}
}
