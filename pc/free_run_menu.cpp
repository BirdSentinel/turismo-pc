#include "free_run_menu.hpp"
#include "free_run_records.hpp"
#include "simulation_courses.hpp"
#include "generated/native/free_run_labels.hpp"
#include <cstring>
extern "C" {
#include "../include/menu_input.h"
int native_free_tab_bar_input(void*,void*);
void native_free_draw_record_time(int,int,int,int,const RecordEntry*,const char*,int);
void menu_list_draw(Info*,int,MenuList*,int,int,int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
void* add_rect_f4(int,const short*,unsigned);
int native_results_menu_palette_color_gtmain(int,int),menu_pulse_channel(int,int);
extern signed char g_gtos_ui_pulse_frame,blink_on;
}
namespace {
thread_local turismo::FreeRunStep* active=nullptr;
thread_local const turismo::RecordDrawing* drawing=nullptr;
}
extern "C" void native_free_play_sfx_pan_west(int id,int,int,int){active->sounds.push_back(id);}
extern "C" void native_free_draw_record_row(int ot,int rank,int maximum,int x,int y,int brightness,const RecordEntry* entry,int,int,int flags,int full){drawing->entry(ot,rank,maximum,x,y,brightness,*entry,flags,full!=0);}
namespace turismo {
FreeRunMenu::FreeRunMenu(const std::filesystem::path& data,const SystemData& system,std::span<const std::uint8_t> state,unsigned course):initial_(course),drawing_(data,system){
    if(course>=21 || state.size()<free_run_records_offset+free_run_records_size)throw std::invalid_argument("Invalid Simulation record screen");
    static_assert(sizeof(RecordEntry)==28);std::memcpy(records_.data(),state.data()+free_run_records_offset,free_run_records_size);
    for(unsigned i=0;i<21;++i)names_[i]=system.course_names.at(system.course_index(std::string(simulation_course_names[i])));
    auto messages=Archive(read_file(data/"MESSAGES.DAT")).extract(6);unsigned index=0;
    for(auto offset:{free_run_offset_g_gtmain_str_menu_records,free_run_offset_g_gtmain_str_total_time_2,free_run_offset_g_gtmain_str_total_time_2+13}){
        if(offset>=messages.size())throw std::invalid_argument("Missing Simulation record label");auto end=std::find(messages.begin()+offset,messages.end(),0);
        if(end==messages.end())throw std::invalid_argument("Unterminated Simulation record label");labels_[index++]=std::string(messages.begin()+offset,end);
    }
    tabs_={21,static_cast<char>(course),240,16,0,reinterpret_cast<char*>(items_.data()),0,static_cast<char>(course),0,0};
}
FreeRunStep FreeRunMenu::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested Simulation record input");FreeRunStep step;InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;struct Reset{~Reset(){active=nullptr;}}reset;
    native_free_tab_bar_input(&tabs_,&input.edge_mask);
    // time_records_update checks both button pairs independently, including while sliding.
    if(pressed&0x6000){step.back=true;step.sounds.push_back(4);}
    if(pressed&0x9000){step.back=true;step.sounds.push_back(2);}return step;
}
void FreeRunMenu::draw(MenuRenderer& renderer,unsigned frame){
    if(drawing)throw std::logic_error("Nested Simulation record rendering");drawing=&drawing_;struct Reset{~Reset(){drawing=nullptr;}}reset;
    g_gtos_ui_pulse_frame=frame%16;blink_on=(frame%33)<24;
    renderer.render([&]{
        bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);bmp_font_draw_string(16,(320-renderer.font.width(3,labels_[0]))/2,17,labels_[0].c_str());
        Info tab{};menu_list_draw(&tab,32,&tabs_,160,56,255,1);
        auto page=[&](unsigned course,int x,int fade){
            font_set_code(2);bmp_font_select(2);int half=fade>>1;
            bmp_font_set_color(native_results_menu_palette_color_gtmain(course==initial_?6:3,course==initial_?menu_pulse_channel(0,half):half));
            bmp_font_draw_string(32,x-renderer.font.width(2,names_[course])/2,48,names_[course].c_str());
            native_free_draw_record_time(32,x,104,fade,&records_[course][1],labels_[1].c_str(),4);
            native_free_draw_record_time(32,x,176,fade,&records_[course][0],labels_[2].c_str(),0);
        };
        if(tab.previous>=0)page(tab.previous,tab.prev_x,tab.prev_alpha);page(tab.current,tab.x,tab.alpha);
        short rect[]={0,48,319,64};add_rect_f4(40,rect,native_results_menu_palette_color_gtmain(5,127));
    });
}
}
