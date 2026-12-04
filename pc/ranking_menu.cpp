#include "ranking_menu.hpp"
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../include/menu_input.h"
int native_rank_tab_bar_input(void*,void*);
int native_rank_scroll_menu_input(ScrollMenu*,unsigned short*);
void native_rank_scroll_menu_clamp_window(ScrollMenu*);
void menu_list_draw(Info*,int,MenuList*,int,int,int,int);
void scroll_menu_draw(int,ScrollMenu*,int,int,int,int,int,void*);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
void* add_rect_f4(int,const short*,unsigned);
int native_results_menu_palette_color_gtmain(int,int),menu_pulse_channel(int,int);
extern signed char g_gtos_ui_pulse_frame,blink_on;
}
namespace {thread_local turismo::RankingStep* active=nullptr;}
extern "C" void native_rank_menu_play_sfx_gtmain(int id){active->sounds.push_back(id);}
extern "C" void native_rank_play_sfx_pan_west(int id,int,int,int){active->sounds.push_back(id);}
namespace turismo {
RankingMenu::RankingMenu(const std::filesystem::path& data,const SystemData& system,std::span<const std::uint8_t> records,bool hifi,unsigned course)
    :initial_(course),drawing_(data,system){
    unsigned count=hifi?3:8;if(records.size()!=2332 || course>=count)throw std::invalid_argument("Invalid ranking table");
    static const char* courses[]={"testline","mountain","short","shortway","autumn","test_in2","highway","circuit"};
    static const char* hi[]={"hifi_shortway","hifi_highway","hifi_outbahn"};
    for(unsigned i=0;i<count;++i){
        bool unlocked=hifi || i<4 || (records[2284+i*4] && records[2285+i*4] && records[2286+i*4]);
        tabs_items_[i].flags=unlocked?3:0x43;
        names_[i]=system.course_names.at(system.course_index(hifi?hi[i]:courses[i]));
        if(names_[i].starts_with("ARCADE "))names_[i].erase(0,7);
        static_assert(sizeof(TimeRecord)==20);
        std::memcpy(records_[i].data(),records.data()+(hifi?1760:320)+i*180+20,160);
    }
    for(auto& row:rows_){row.flags=8;row.data=const_cast<char*>("");}
    tabs_={static_cast<char>(count),static_cast<char>(course),240,16,0,reinterpret_cast<char*>(tabs_items_.data()),0,static_cast<char>(course),0,0};
    list_={8,2,4,0,rows_.data(),1,32,0,0,2,0,0};
}
RankingStep RankingMenu::update(std::uint16_t pressed,std::uint16_t repeated){
    if(active)throw std::logic_error("Nested ranking input");RankingStep step;InputState input{};input.active=1;input.pressed=pressed;input.repeated=repeated;
    active=&step;struct Reset {~Reset(){active=nullptr;}} reset;
    native_rank_tab_bar_input(&tabs_,&input.edge_mask);
    int choice=native_rank_scroll_menu_input(&list_,&input.edge_mask);native_rank_scroll_menu_clamp_window(&list_);
    if(choice==SCROLL_MENU_CANCEL){step.back=true;step.sounds.push_back(2);}
    else if(choice!=SCROLL_MENU_NONE){step.back=true;step.sounds.push_back(4);}return step;
}
void RankingMenu::draw(MenuRenderer& renderer,unsigned frame){
    g_gtos_ui_pulse_frame=frame%16;blink_on=(frame%33)<24;
    renderer.render([&]{
        bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);
        bmp_font_draw_string(16,(320-renderer.font.width(3,"Records"))/2,17,"Records");
        Info tab{};menu_list_draw(&tab,32,&tabs_,160,56,255,1);
        auto page=[&](unsigned course,int x,int brightness,bool preserve){
            auto scroll=list_;MenuLayout layout{};scroll_menu_draw(32,&scroll,x,76,0,brightness,1,&layout);
            font_set_code(2);bmp_font_select(2);
            bmp_font_set_color(native_results_menu_palette_color_gtmain(course==initial_?6:3,course==initial_?menu_pulse_channel(0,brightness>>1):brightness>>1));
            bmp_font_draw_string(32,x-renderer.font.width(2,names_[course])/2,48,names_[course].c_str());
            for(unsigned i=0;i<24 && layout.idx[i]>=0;++i){unsigned row=layout.idx[i];
                drawing_.row(32,row,8,x-122,layout.y[i],static_cast<unsigned char>(layout.alpha[i]),records_[course][row]);}
            if(preserve){list_.scroll_direction=scroll.scroll_direction;list_.scroll_timer=scroll.scroll_timer;}
        };
        if(tab.previous>=0)page(tab.previous,tab.prev_x,tab.prev_alpha,false);
        page(tab.current,tab.x,tab.alpha,true);
        short rect[]={0,48,319,64};add_rect_f4(40,rect,native_results_menu_palette_color_gtmain(5,127));
    });
}
}
